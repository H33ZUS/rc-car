#include "custom-protocol.h"
#include "network-utils.h"

#ifdef WIO_TERMINAL
#include "Arduino.h"
#define current_millis() millis()
#else
#include <chrono>
#define current_millis() static_cast<uint32_t>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count())
#endif


PacketHeader construct_packet_header(DataType type) {
  return PacketHeader { static_cast<uint8_t>(type), current_millis() };
}

AuthPacket custom_prot::construct_auth_packet(AuthHeader auth_header) {
  AuthPacket auth_packet = { };
  PacketHeader packet_header = construct_packet_header(DataType::Authentication);

  auth_header.key = net_utils::htonll(auth_header.key);

  packet_header.type = DataType::Authentication;
  auth_packet.packet_header = packet_header;
  auth_packet.auth_header = auth_header;

  return auth_packet;
}

// Mainly for desktop sending to computer
InputPacket custom_prot::construct_input_packet(InputData input_data) {
  InputPacket input_packet = { };
  PacketHeader packet_header = construct_packet_header(DataType::Input);

  packet_header.type = DataType::Input;
  input_packet.packet_header = packet_header;
  input_packet.input_data = input_data;

  return input_packet;
}

UltrasonicPacket custom_prot::construct_ultrasonic_packet(UltrasonicSensorData sensor_data) {
  UltrasonicPacket ultrasonic_packet = { };
  PacketHeader packet_header = { };

  packet_header.type = DataType::UltrasonicSensor;
  ultrasonic_packet.packet_header = packet_header;
  ultrasonic_packet.sensor_data = sensor_data;

  return ultrasonic_packet;
}

//recieves a constructed struct and builds it into a packet that then gets returned
AccelerometerPacket custom_prot::construct_accelerometer_packet(AccelerometerData accel_data){
  AccelerometerPacket accel_packet = { };
  PacketHeader packet_header = { };

  packet_header.type = DataType::Accelerometer;
  accel_packet.packet_header = packet_header;
  accel_packet.accel_data = accel_data;

  return accel_packet;
}

SpeedModePacket custom_prot::construct_speed_mode_packet(SpeedModeData speed_mode_data) {
  SpeedModePacket speed_mode_packet = { };
  PacketHeader packet_header = construct_packet_header(DataType::SpeedModeSwitch);

  packet_header.type = DataType::SpeedModeSwitch;
  speed_mode_packet.packet_header = packet_header;
  speed_mode_packet.speed_mode_data = speed_mode_data;

  return speed_mode_packet;
}

WifiPacket custom_prot::construct_wifi_packet(WifiData wifi_data) {
  WifiPacket wifi_packet = { };
  PacketHeader packet_header = { };

  packet_header.type = DataType::Wifi;
  wifi_packet.packet_header = packet_header;
  wifi_packet.wifi_data = wifi_data;

  return wifi_packet;
}

AuthHeader custom_prot::auth_to_host_order(AuthHeader auth_header) {
  auth_header.key = net_utils::ntohll(auth_header.key);
  return auth_header;
}

AuthHeader custom_prot::auth_to_net_order(AuthHeader auth_header) {
  auth_header.key = net_utils::htonll(auth_header.key);
  return auth_header;
}

UltrasonicSensorData custom_prot::ultrasonic_to_host_order(UltrasonicSensorData sensor_data) {
  UltrasonicSensorData data = sensor_data;
  data.left = net_utils::ntohl(data.left);
  data.right = net_utils::ntohl(data.right);
  data.straight = net_utils::ntohl(data.straight);
  return data;
}

UltrasonicSensorData custom_prot::ultrasonic_to_net_order(UltrasonicSensorData sensor_data) {
  // This is an involution.
  return custom_prot::ultrasonic_to_host_order(sensor_data);
}

//method to handle unsigned integer conversion
AccelerometerData custom_prot::accelerometer_to_host_order(AccelerometerData accel_data) {
  AccelerometerData data = accel_data;
  /*data.x_gforce = net_utils::ntohl(data.x_gforce);
  data.y_gforce = net_utils::ntohl(data.y_gforce);
  data.z_gforce = net_utils::ntohl(data.z_gforce);*/
  return data;
}

AccelerometerData custom_prot::accelerometer_to_net_order(AccelerometerData accel_data) {
  return custom_prot::accelerometer_to_host_order(accel_data);
}

HeartbeatPacket custom_prot::construct_heartbeat_packet(){
  HeartbeatPacket packet = { };
  packet.packet_header.type = DataType::Heartbeat;
  return packet;
}

WifiData custom_prot::wifi_to_host_order(WifiData wifi_data) {
  WifiData data = wifi_data;
  data.dbm = net_utils::ntohl(data.dbm);
  return data;
}

WifiData custom_prot::wifi_to_net_order(WifiData wifi_data) {
  return custom_prot::wifi_to_host_order(wifi_data);
}