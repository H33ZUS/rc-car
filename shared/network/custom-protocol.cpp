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

AuthHeader custom_prot::auth_to_host_order(AuthHeader auth_header) {
  auth_header.key = net_utils::ntohll(auth_header.key);
  return auth_header;
}

AuthHeader custom_prot::auth_to_net_order(AuthHeader auth_header) {
  auth_header.key = net_utils::htonll(auth_header.key);
  return auth_header;
}
