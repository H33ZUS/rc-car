#ifndef NETWORKING_H
#define NETWORKING_H

#include "IPAddress.h"

#include "network/custom-protocol.h"
#include "ultrasonic-sensor.h"


namespace net {
  bool init(const char* ssid, const char* password, int listen_port);
  void process_incoming_packets();

  namespace heartbeat {
    // Returns the time of the last heartbeat
    unsigned long get_last_heartbeat();
  }

  namespace sensor {
    void send_data(const ultrasonic::Data& data);
  }

  namespace wifi {
    void connect_to_ssid(const char* ssid, const char* password);
    IPAddress get_local_ipv4();
  }

  namespace auth {
    void set_unauthenticated();
  }
}

#endif
