#ifndef NETWORK_UTILS_H
#define NETWORK_UTILS_H

#include <stdint.h>

// Macro version of HTONLL
#define PP_HTONLL(x) ((((x) & 0x00000000000000ffUL) << 56 ) | \
                       (((x) & 0x000000000000ff00UL) << 40 ) | \
                       (((x) & 0x0000000000ff0000UL) << 24) | \
                       (((x) & 0x00000000ff000000UL) << 8  ) | \
                       (((x) & 0x000000ff00000000UL) >> 8  ) | \
                       (((x) & 0x0000ff0000000000UL) >> 24 ) | \
                       (((x) & 0x00ff000000000000UL) >> 40 ) | \
                       (((x) & 0xff00000000000000UL) >> 56 ))

#define PP_HTONL(x) ((((x) & 0x000000ff) << 24) | \
                    (((x) & 0x0000ff00) << 8 ) | \
                    (((x) & 0x00ff0000) >> 8 ) | \
                    (((x) & 0xff000000) >> 24))

namespace net_utils {
  uint64_t htonll(uint64_t value);
  uint64_t ntohll(uint64_t value);

  uint32_t htonl(uint32_t value);
  uint32_t ntohl(uint32_t value);
}

#endif // NETWORK_UTILS_H
