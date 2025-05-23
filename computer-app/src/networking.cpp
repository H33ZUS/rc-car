#include "networking.h"
#include "input-handler.h"
#include "timer.h"
#include "data-bridge.h"
#include "heartbeat.h"

#include <cstring>
#include <print>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <sys/poll.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#endif

#ifdef _WIN32
#define ISVALIDSOCKET(s) ((s) != INVALID_SOCKET)
#define CLOSESOCKET(s) closesocket(s)
#define GETSOCKETERRNO() (WSAGetLastError())
#define SOCKET_BUFFER char
#else
#define ISVALIDSOCKET(s) ((s) >= 0)
#define CLOSESOCKET(s) close(s)
#define GETSOCKETERRNO() (errno)
#define SOCKET_BUFFER void
#endif

namespace net {
    namespace internal {
        sockaddr_in server_address;
        bool is_authenticated = false;
        SOCKET active_socket = -1;

        std::string system_error_to_string(int error) {
            static char message[512] = {0};
            #ifdef _WIN32
            FormatMessage(
                FORMAT_MESSAGE_FROM_SYSTEM|FORMAT_MESSAGE_IGNORE_INSERTS,
                0, error, 0, message, 512, 0);
            return std::string(message);
            #else
            return std::string(strerror(errno));
            #endif
        }

        std::expected<void, Error> set_socket_non_block(SOCKET socket) {
            if (!ISVALIDSOCKET(socket))
                return std::unexpected(Error::InvalidSocket);

            #ifdef _WIN32
            unsigned long flag = 1;
            int result = ioctlsocket(socket, FIONBIO, &flag);
            if (result == -1)
                return std::unexpected(Error::SystemError);
            #else
            int flags = fcntl(socket, F_GETFL, 0);
            if (flags == -1)
                return std::unexpected(Error::SystemError);

            int result = fcntl(socket, F_SETFL, flags | O_NONBLOCK);
            if (result == -1)
                return std::unexpected(Error::SystemError);
            #endif
            return { };
        }
    }

    namespace transport {
        std::expected<int, net::Error> send_data(SOCKET socket, const SOCKET_BUFFER* data, size_t len) {
            if(!ISVALIDSOCKET(socket)) {
                return std::unexpected(Error::InvalidSocket);
            }

            int n = sendto(socket,
                           data,
                           len,
                           0,
                           (sockaddr*)(&internal::server_address),
                           sizeof(internal::server_address));
            if (n != -1) {
                return n;
            } else {
                return std::unexpected(Error::SystemError);
            }
        }

        std::expected<int, net::Error> recv_data(SOCKET socket, SOCKET_BUFFER* data, size_t len, int flags = 0) {
            int bytes_read = recv(socket, data, len, flags); 

            if (bytes_read == -1) {
                #ifdef _WIN32
                if (GETSOCKETERRNO() == WSAEWOULDBLOCK)
                #else
                if (GETSOCKETERRNO() == EAGAIN || GETSOCKETERRNO() == EWOULDBLOCK)
                #endif
                    return std::unexpected(Error::NoAvailableData);
                else
                    return std::unexpected(Error::SystemError);
            }
            return bytes_read;
        }
    }

    std::expected<void, Error> initialize_winsock() {
        #ifdef _WIN32
        WSADATA data;
        WORD requested_version = MAKEWORD(2, 2);

        // WSAStartup does not set WSAGetLastError, only returns the error
        int result = WSAStartup(requested_version, &data);
        if (result != 0) {
            return std::unexpected(Error::SystemError);
        }
        #endif

        return { };
    }

    void cleanup() {
        #ifdef _WIN32
        WSACleanup();
        #endif
    }

    std::expected<SOCKET, Error> connect(const char *server_ip, uint16_t port) {
        // IPv4 addresse
        int address_family = AF_INET;

        // Initialize udp socket
        int server_socket = socket(address_family, SOCK_DGRAM, 0); 
        if (!ISVALIDSOCKET(server_socket)) {
            net::cleanup();
            return std::unexpected(Error::InvalidSocket);
        }

        auto non_block_result = internal::set_socket_non_block(server_socket);
        if (!non_block_result) {
            std::println("Failed to set socket as non-blocking: {}", error::to_string(non_block_result.error()));
            return std::unexpected(non_block_result.error());
        }
  
        // Use ipv4
        internal::server_address.sin_family = address_family; 
        internal::server_address.sin_port = htons(port);
        if(inet_pton(address_family, server_ip, &internal::server_address.sin_addr)) {
            internal::active_socket = server_socket;
            return server_socket;
        } else {
            return std::unexpected(Error::SystemError);
        }
    }

    namespace error {
        std::string  to_string(const Error& error) {
            switch (error) {
                case Error::SystemError:
                    return std::format("System error: {}", internal::system_error_to_string(GETSOCKETERRNO()));
                case Error::PartialRead:
                    return std::string("Partial read");
                case Error::FailedAuth:
                    return std::string("Failed auth");
                case Error::InvalidInput:
                    return std::string("Invalid Input");
                case Error::NoAvailableData:
                    return std::string("No data available to read");
                case Error::InvalidPacketType:
                    return std::string("Invalid packet type");
                case Error::Unknown:
                    return std::string("Unknown error");
                default:
                    return std::format("Unrecognized error {}", (int)error);
            }
        }
    }
    namespace auth {
        std::expected<void, Error> send_auth() {
            return auth::send_auth(internal::active_socket);
        }

        bool is_authenticated() {
          return internal::is_authenticated;
        }

        void set_unauthenticated() {
          internal::is_authenticated = false;
        }

        std::expected<void, Error> send_auth(SOCKET socket) {
            AuthHeader auth_header = { KEY_AUTH };
            AuthPacket packet = custom_prot::construct_auth_packet(auth_header);

            auto return_val = transport::send_data(socket, (SOCKET_BUFFER*)(&packet), sizeof(packet));
            if (!return_val) {
                return std::unexpected(return_val.error());
            } else {
                return { };
            }
        }

        std::expected<void, Error> validate_auth(const AuthHeader& auth_packet) {
            AuthHeader host_auth = custom_prot::auth_to_host_order(auth_packet);

            if (host_auth.key != KEY_OK_RESPONSE) {
                return std::unexpected(Error::FailedAuth);
            }
            return { };
        }
    }

    namespace user_input {
        std::expected<void, Error> send_input_packet(SOCKET socket, InputData input_data) {
            InputPacket packet = custom_prot::construct_input_packet(input_data);
            auto result = transport::send_data(socket, (SOCKET_BUFFER*)(&packet), sizeof(packet));

            if (!result){
                return std::unexpected(result.error());
            }

            return { };
        }

        std::expected<void, Error> send_speed_mode_packet(SOCKET socket, SpeedModeData speed_mode_data) {
            SpeedModePacket packet = custom_prot::construct_speed_mode_packet(speed_mode_data);
            auto result = transport::send_data(socket, (SOCKET_BUFFER*)(&packet), sizeof(packet));

            if (!result) {
                return std::unexpected(result.error());
            }

            return { };
        }

        // Set when packets are sent, used in should_retransmit_input to avoid too frequent re-sends of input
        auto last_send = timer::now();
        void send_input_state(const input_handler::InputState& state) {
            InputData data = { state.forward, state.backward, state.left, state.right };
            auto ret = net::user_input::send_input_packet(internal::active_socket, data);

            if (!ret) {
                std::println("Failed to send input data. Err: {}", net::error::to_string(ret.error()));
            } else {
                last_send = timer::now();
            }
        }
        
        void send_speed_mode_state(const int state) {
            SpeedModeData speed_mode_data = (SpeedModeData)state;
            if (speed_mode_data >= SpeedModeData::last) {
                std::println("Illegal speed mode.");
            }

            auto ret = net::user_input::send_speed_mode_packet(internal::active_socket, speed_mode_data);

            if (!ret) {
                std::println("Failed to send speed mode data. Err: {}", net::error::to_string(ret.error()));
            } else {
                last_send = timer::now();
            }
        }
        
        void key_event_callback(const input_handler::InputState& state) {
            send_input_state(state);
        }

        // Used to register an event callback for keypresses
        std::expected<void, Error> register_key_event_callback() {
            auto register_ret = input_handler::register_key_event_callback(user_input::key_event_callback);
            if (!register_ret) {
                if (register_ret.error() == input_handler::Error::CallbackAlreadyRegistered)
                    return std::unexpected(Error::CallbackOccupied);
                else
                    return std::unexpected(Error::Unknown);
            }

            return { };
        }

        // Used to check if we are free to retransmit the last sent input again
        bool should_retransmit_input() {
            auto elapsed_millis = timer::duration_millis(last_send, timer::now());

            // From iterative testing, 10ms re-sends makes lost packets unnoticeable to the user in most cases
            const int retransmit_delay = 10;
            return elapsed_millis > retransmit_delay;
        }
    }

    namespace heartbeat {
        void send_heartbeat() {
            if (!internal::is_authenticated){
                return;
            }

            HeartbeatPacket packet = custom_prot::construct_heartbeat_packet();
            auto result = transport::send_data(internal::active_socket, (SOCKET_BUFFER*)(&packet), sizeof(packet));

            if (!result){
                std::println("Failed to send");
            }
        }
    }

    namespace latency {
        static constexpr int history_length = 10;
        static uint64_t latency_history[10] = { };

        // Add a new measurement to the latency history
        void add_entry(uint64_t ms) {
            static int current_counter = 0;
            if (current_counter > history_length)
                current_counter = 0;

            latency_history[current_counter] = ms;
            current_counter++;
        }

        int get_avg_input_latency() {
            uint64_t total_latency = 0;
            for(int i = 0; i < history_length; ++i)
                total_latency += latency_history[i];

            if (total_latency) {
                return (total_latency / history_length);
            } else {
                return 0;
            }
        }
    }

    namespace packet_handling {
        std::expected<bool, Error> has_pending_data(SOCKET socket, int timeout) {
            pollfd pfd;
            pfd.fd = socket;
            // We are only interested in the POLLIN event
            pfd.events = POLLIN;

            int ret;
            #ifdef _WIN32
            ret = WSAPoll(&pfd, 1, timeout);
            #else
            ret = poll(&pfd, 1, timeout);
            #endif

            if (ret == -1) {
                return std::unexpected(Error::SystemError);
            } else {
                // If ret == 0 there's no data available
                if (ret == 0) {
                    return false;
                }
                else if (pfd.revents & POLLIN) {
                    return true;
                }
                else {
                    //std::println("Poll reported unrecognized event {}", ret);
                    return false;
                }
            }
        }

        std::expected<void, Error> process_packets(SOCKET socket) {
            if (has_pending_data(socket, 0)) {
                char buffer[255] = { };
                auto recv_result = transport::recv_data(socket, (SOCKET_BUFFER*)(&buffer), sizeof(buffer), 0);
                if (!recv_result) {
                    // If we actually don't have any data to read return
                    if (recv_result.error() == Error::NoAvailableData)
                        return { };

                    std::println("Failed to read packet header {} | {}", (int)recv_result.error(), error::to_string(recv_result.error()));
                    return std::unexpected(recv_result.error());
                }

                // Num read bytes
                int packet_bytes = *recv_result;
                PacketHeader *packet_header = (PacketHeader*)buffer;
                if (!packet_header) { // Can never be sure enough
                    return std::unexpected(Error::InvalidInput);
                }


                switch(packet_header->type) {
                    case DataType::Authentication: {
                        AuthPacket *packet = (AuthPacket*)(buffer);
                        if (packet_bytes < sizeof(AuthPacket)) {
                            std::println("Remaining bytes are smaller than auth packet {}/{}", packet_bytes, sizeof(AuthPacket));
                            return std::unexpected(Error::PartialRead);
                        }

                        if (!packet || !net::auth::validate_auth(packet->auth_header)) {
                            std::println("Authentication failed");
                            return std::unexpected(Error::FailedAuth);
                        } else {
                            std::println("Authentication successful");
                            internal::is_authenticated = true;
                        }

                        break;
                    }

                    case DataType::TimestampSync: {
                        // Roundtrip latency, half it to get the one way latency
                        uint64_t one_way_latency = (timer::now_ms() - packet_header->timestamp) / 2;
                        latency::add_entry(one_way_latency);
                        break;
                    }
                    
                    case DataType::UltrasonicSensor: {
                        UltrasonicPacket *packet = (UltrasonicPacket*)(buffer);
                        if (packet_bytes < sizeof(UltrasonicPacket)) {
                            std::println("Remaining bytes are smaller than auth packet {}/{}", packet_bytes, sizeof(UltrasonicPacket));
                            return std::unexpected(Error::PartialRead);
                        }
                        UltrasonicSensorData data = custom_prot::ultrasonic_to_host_order(packet->sensor_data);
                        data_bridge::receive::ultrasonic_data(data);
                        break;
                    }
                    
                    //retrieval of sent accelerometer packets with some error handling
                    case DataType::Accelerometer: {
                        AccelerometerPacket *packet = (AccelerometerPacket*)(buffer);
                        if (packet_bytes < sizeof(AccelerometerPacket)) {
                            std::println("Remaining bytes are smaller than auth packet {}/{}", packet_bytes, sizeof(AccelerometerPacket));
                            return std::unexpected(Error::PartialRead);
                        }
                        AccelerometerData data = custom_prot::accelerometer_to_host_order(packet->accel_data);
                        data_bridge::receive::accelerometer_data(data);
                        break;
                    }

                    case DataType::Heartbeat: {
                        heartbeat_header::update_last_response();
                        break;
                    }

                    case DataType::Wifi: {
                        WifiPacket *packet = (WifiPacket*)(buffer);
                        if (packet_bytes < sizeof(WifiPacket)) {
                            std::println("Remaining bytes are smaller than auth packet {}/{}", packet_bytes, sizeof(UltrasonicPacket));
                            return std::unexpected(Error::PartialRead);
                        }
                        WifiData data = custom_prot::wifi_to_host_order(packet->wifi_data);
                        data_bridge::receive::dbm_data(data);
                        break;
                    }
                    
                    default:
                        std::println("Encountered unrecognized data type {}", packet_header->type);
                        return std::unexpected(Error::InvalidPacketType);
                }
            }
            // If no pending data, return
            return { };
        }
    }
}
