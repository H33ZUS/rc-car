#include "custom-protocol.h"
#include "network-utils.h"

AuthPacket custom_prot::construct_auth_packet(AuthHeader auth_header) {
  AuthPacket auth_packet = { };
  PacketHeader packet_header = { };

  auth_header.key = net_utils::htonll(auth_header.key);

  packet_header.type = DataType::Authentication;
  auth_packet.packet_header = packet_header;
  auth_packet.auth_header = auth_header;

  return auth_packet;
}

// Mainly for desktop sending to computer
InputPacket custom_prot::construct_input_packet(InputData input_data) {
  InputPacket input_packet = { };
  PacketHeader packet_header = { };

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