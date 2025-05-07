#include "network-utils.h"

// Host to Network byte order
uint64_t net_utils::htonll(uint64_t value) {
  #ifndef BYTE_ORDER // ifndef manually figure out the byteorder
  int end = 42;
  if (*(char*)(&end) == 42) { 
    // Little endian
    return PP_HTONLL(value);
  } else {
    // Big endian
    return value;
  }
  #else
  if (BYTE_ORDER == LITTLE_ENDIAN) {
    return PP_HTONLL(value);
  } else {
    return value;
  }
  #endif
}

// Network to Host byte order
uint64_t net_utils::ntohll(uint64_t value) {
  return net_utils::htonll(value);
}

uint32_t net_utils::htonl(uint32_t value) {
  #ifndef BYTE_ORDER // ifndef manually figure out the byteorder
  int end = 42;
  if (*(char*)(&end) == 42) { 
    // Little endian
    return PP_HTONL(value);
  } else {
    // Big endian
    return value;
  }
  #else
  if (BYTE_ORDER == LITTLE_ENDIAN) {
    return PP_HTONL(value);
  } else {
    return value;
  }
  #endif
}

uint32_t net_utils::ntohl(uint32_t value) {
  return net_utils::htonl(value);
}