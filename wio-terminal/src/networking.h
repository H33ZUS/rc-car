#ifndef NETWORKING_H
#define NETWORKING_H

#include "IPAddress.h"

#include "../../shared/network/custom-protocol.h"

namespace net {
  bool init(const char* ssid, const char* password, int listen_port);
  void process_incoming_packets();

  namespace wifi {
    void connect_to_ssid(const char* ssid, const char* password);
    IPAddress get_local_ipv4();
  }
}

#endif
