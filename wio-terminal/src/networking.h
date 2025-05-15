#ifndef NETWORKING_H
#define NETWORKING_H

#include "IPAddress.h"

#include "network/custom-protocol.h"
#include "ultrasonic-sensor.h"


namespace net {
  bool init(const char* ssid, const char* password, int listen_port);
  void process_incoming_packets();
  void set_last_heartbeat(unsigned long time);
  unsigned long get_last_heartbeat();
  void send_heartbeat_confirmation();

  void update_connection_status();

  bool is_client_connected();

  namespace sensor {
    void send_data(const ultrasonic::Data& data);
  }

  namespace wifi {
    void connect_to_ssid(const char* ssid, const char* password);
    IPAddress get_local_ipv4();
  }
}

#endif
