#ifndef NETWORKING_H
#define NETWORKING_H

#include "IPAddress.h"

#include "../../shared/network/custom-protocol.h"
#include "ultrasonic-sensor.h"

namespace net {

  struct Data {
    uint32_t dbm;
  };

  bool init(const char* ssid, const char* password, int listen_port);
  void process_incoming_packets();

  namespace sensor {
    void send_data(const ultrasonic::Data& data);
  }

  namespace wifi {
    void connect_to_ssid(const char* ssid, const char* password);
    IPAddress get_local_ipv4();
    net::Data get_wifi_strength();
    void process_wifi_data();
  }
}

#endif
