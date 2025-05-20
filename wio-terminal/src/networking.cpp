#include "networking.h"

#include "IPAddress.h"
#include "WVariant.h"
#include "WiFi.h"
#include "custom-protocol.h"
#include "network-utils.h"
#include "input-handler.h"
#include "rpcWiFi.h"
#include "WiFiUdp.h"
#include "speed-mode-handler.h"


// 10x the size of the biggest supported udp packet, placeholder
#define MAX_PACKET_SIZE 50

static unsigned long last_heartbeat_time = 0;

namespace net {
    namespace internal {
        WiFiUDP udp;
        IPAddress client_ip = INADDR_NONE;
        uint16_t client_port = 0;


        void discard_bytes(size_t num_bytes) {
            while (num_bytes > 0) {
                int c = internal::udp.read();
                if (c == -1) {
                    internal::udp.clear();
                    break;
                } else {
                    num_bytes--;
                }
            }
        }

        size_t send_data(const void* data, size_t len, IPAddress ip, uint16_t port) {
            if (!data) {
                Serial.printf("Unable to send data, passed data was a nullptr\n");
                return 0;
            }

            if (!port || ip == INADDR_NONE) {
                Serial.printf("Unable to send data, invalid address:port passed\n");
                return 0;
            }

            internal::udp.beginPacket(ip, port);
            size_t sent_bytes = internal::udp.write((uint8_t*)(data), len);
            internal::udp.endPacket();

            return sent_bytes;
        }

        size_t checked_read(uint8_t* out_data, size_t len) {
            int read_bytes = internal::udp.read(out_data, len);

            if(read_bytes > 0) {
                return read_bytes;
            } else {
                return 0;
            }
        }
    }

    namespace sensor {
        void send_data(const ultrasonic::Data& data) {
            UltrasonicSensorData sensor_data = { };
            sensor_data.left = data.left;
            sensor_data.right = data.right;
            sensor_data.straight = data.straight;
            UltrasonicPacket net_data = custom_prot::construct_ultrasonic_packet(sensor_data);
            net_data.sensor_data = custom_prot::ultrasonic_to_net_order(net_data.sensor_data);
            internal::send_data(&net_data, sizeof(net_data), internal::client_ip, internal::client_port);
        }
    }

    namespace accelerometer {
        void send_data(const grove_accel::Data& data) {
            //packs the recieved data into a struct to be then sent further
            AccelerometerData accel_data = { };
            accel_data.x_axis = data.x_axis;
            accel_data.y_axis = data.y_axis;
            accel_data.z_axis = data.z_axis;
            accel_data.x_gforce = data.x_gforce;
            accel_data.y_gforce = data.y_gforce;
            accel_data.z_gforce = data.z_gforce;

            AccelerometerPacket net_data = custom_prot::construct_accelerometer_packet(accel_data);
            net_data.accel_data = custom_prot::accelerometer_to_net_order(net_data.accel_data);
            internal::send_data(&net_data, sizeof(net_data), internal::client_ip, internal::client_port);
        }
    }

    namespace wifi {
        void connect_to_ssid(const char* ssid, const char* password ) {
            // Set WiFi to station mode and disconnect from an AP if it was previously connected
            WiFi.mode(WIFI_STA);
            WiFi.disconnect();

            Serial.printf("Connecting to WiFi.\n");
            WiFi.begin(ssid, password);

            // Keep retrying until we connect successfully
            while (WiFi.status() != WL_CONNECTED) {
                delay(500);
                Serial.printf("Connecting to WiFi..\n");
                WiFi.begin(ssid, password);
            }

            Serial.printf("Successfully connected to WiFi\n");
            Serial.printf("IP Address: %s\n", WiFi.localIP().toString().c_str());
        }

        IPAddress get_local_ipv4() {
            return WiFi.localIP();
        }
        
        Data get_wifi_strength() {
            net::Data data = { };
            data.dbm = WiFi.RSSI();
            return data;
        }

        void send_wifi_strength(const net::Data& data) {
            WifiData wifi_data = { };
            wifi_data.dbm = data.dbm;

            WifiPacket net_data = custom_prot::construct_wifi_packet(wifi_data);
            net_data.wifi_data = custom_prot::wifi_to_net_order(net_data.wifi_data);
            internal::send_data(&net_data, sizeof(net_data), internal::client_ip, internal::client_port);
        }

        void process_wifi_data() {
            Data data = get_wifi_strength();
            send_wifi_strength(data);
        }
            
        }

    namespace auth {
        void send_auth(uint64_t key, IPAddress ip, uint16_t port) {
            AuthHeader header = { key };
            AuthPacket auth_packet = custom_prot::construct_auth_packet(header);

            internal::send_data(&auth_packet, sizeof(auth_packet), ip, port);
        }

        void process_auth_request(const AuthHeader auth_header, IPAddress incoming_ip, uint16_t incoming_port) {
          AuthHeader host_auth_header = custom_prot::auth_to_host_order(auth_header);

          if (host_auth_header.key == KEY_AUTH) {
            Serial.printf("Client sent valid key!\n");
            internal::client_ip = incoming_ip;
            internal::client_port = incoming_port;
            send_auth(KEY_OK_RESPONSE, internal::client_ip, internal::client_port);
          } else {
            Serial.printf("Client sent invalid key. KEY: %llX\n", auth_header.key);
            send_auth(KEY_INVALID_RESPONSE, internal::client_ip, internal::client_port);
          }
        }

        void set_unauthenticated() {
            internal::client_ip = INADDR_NONE;
            internal::client_port = 0;
        }
    }

    namespace input {
        void process_input_data(InputData input_data) {
            input_handler::process_input_data(input_data);
        }
    }

    namespace speed_mode {
        void process_speed_mode_data(SpeedModeData speed_mode_data) {
            speed_mode_handler::process_speed_mode_data(speed_mode_data);
        }
    }

    namespace latency {
        static uint8_t packet_counter = 0;

        void handle_header(PacketHeader* packet_header) {
            // How many packets should pass between echoing back the header
            static const int echo_spacing = 10;
            packet_counter++;
            // Echo back the packet header to the client with a modified type
            // Leave timestamp untouched as we pass the client roundtrip time
            if (packet_counter == echo_spacing) {
                // Reset counter (avoid overflow)
                packet_counter = 0;
                packet_header->type = TimestampSync;
                net::internal::send_data(packet_header, sizeof(PacketHeader), internal::client_ip, internal::client_port);
            }
        }
    }
    
    bool init(const char *ssid, const char *password, int listen_port) {
        net::wifi::connect_to_ssid(ssid, password);

        int status = internal::udp.begin(listen_port);

        return status != 0;
    }

    namespace heartbeat {
        void set_last_received(unsigned long time) {
            last_heartbeat_time = time;
        }

        unsigned long get_last_heartbeat() {
            return last_heartbeat_time;
        }

        void send_confirmation() {
            PacketHeader response;
            response.type = DataType::Heartbeat;
            internal::send_data(&response, sizeof(response), internal::client_ip, internal::client_port);
        }
    }

    void process_incoming_packets() {
        int packet_size = 0; 

        while ((packet_size = internal::udp.parsePacket()) > 0) {
            IPAddress incoming_ip = internal::udp.remoteIP();
            uint16_t incoming_port = internal::udp.remotePort();

            // Read packet header
            char buffer[MAX_PACKET_SIZE];
            size_t read_bytes = internal::checked_read((uint8_t*)(buffer), sizeof(buffer));
            if (read_bytes == 0 || read_bytes < sizeof(PacketHeader)) {
                Serial.printf("Failed to read packet header. Discarding packet\n");
                return;
            }

            PacketHeader *packet_header = (PacketHeader*)(buffer);
            if (packet_header->type != DataType::Authentication) {
                if (incoming_ip != internal::client_ip || incoming_port != internal::client_port) {
                    Serial.printf("Received non-auth packet from unauthorized client. %s:%i\n",
                              incoming_ip.toString().c_str(), incoming_port);
                    return;
                }
            }

            switch (packet_header->type) {
                case DataType::Authentication: {
                    AuthPacket* packet = (AuthPacket*)(buffer);
                    if (packet_size != sizeof(AuthPacket)) {
                        Serial.printf("Packet size does not match auth header. %i/%i\n", packet_size, sizeof(AuthHeader));
                        return;
                    }

                    if (packet && packet->auth_header.key) {
                        auth::process_auth_request(packet->auth_header, incoming_ip, incoming_port);
                    } else {
                        Serial.printf("Failed to read auth header. Discarding.\n");
                        return;
                    }
                    break;
                }
                case DataType::Input: {
                    InputPacket *packet = (InputPacket*)(buffer);
                    if (packet_size != sizeof(InputPacket)) {
                        Serial.printf("Packet size does not match input data. %i/%i\n", packet_size, sizeof(InputData));
                        return;
                    }

                    if (read_bytes > 0) {
                        // Echoes back packet header to client if criteria are met
                        latency::handle_header(packet_header);

                        input::process_input_data(packet->input_data);
                    } else {
                        Serial.printf("Failed to read input header. Discarding.\n");
                        return;
                    }
                    break;
                }

                case DataType::Heartbeat: {
                    heartbeat::set_last_received(millis());
                    heartbeat::send_confirmation();
                    break;
                }

                case DataType::SpeedModeSwitch: {
                    SpeedModePacket *packet = (SpeedModePacket*)(buffer);
                    if (packet_size != sizeof(SpeedModePacket)) {
                        Serial.printf("Packet size does not match speed mode data. %i/%i\n", packet_size, sizeof(SpeedModePacket));
                        return;
                    }

                    if (read_bytes > 0) {
                        speed_mode::process_speed_mode_data((SpeedModeData)packet->speed_mode_data);
                    } else {
                        Serial.printf("Failed to read speed mode data. Discarding.\n");
                        return;
                    }
                    break;
                }
                default:
                    Serial.printf("Received invalid packet type: %i\n", packet_header->type);
                break;
            }

        }
    }
}
