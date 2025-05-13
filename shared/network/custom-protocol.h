#ifndef NETWORK_H
#define NETWORK_H

#include <stdint.h>

#define KEY_AUTH             (uint64_t)(0xD17114)
#define KEY_OK_RESPONSE      (uint64_t)(0x07)
#define KEY_INVALID_RESPONSE (uint64_t)(0xBA11)

typedef enum _DataType {
    Input = 0,
    Authentication = 1,
    UltrasonicSensor = 2,
    Accelerometer = 3,
} DataType;

typedef struct _PacketHeader {
    uint8_t type;
} PacketHeader;

typedef struct _InputData {
  uint8_t f; // Forwards
  uint8_t b; // Backwards
  uint8_t l; // Left
  uint8_t r; // Right
} InputData;

struct AuthHeader {
  uint64_t key;
};

struct UltrasonicSensorData {
  uint32_t straight;
  uint32_t left;
  uint32_t right;
};

//the accelerometer struct/all the data that is sent around and of use
struct AccelerometerData {
  int8_t x_axis;
  int8_t y_axis;
  int8_t z_axis;
  float x_gforce;
  float y_gforce;
  float z_gforce;
};

// Important to make sure we have no padding
#pragma pack(push, 1)
struct AuthPacket {
  PacketHeader packet_header;
  AuthHeader auth_header;
};

struct InputPacket {
  PacketHeader packet_header;
  InputData input_data;
};

struct AccelerometerPacket {
  PacketHeader packet_header;
  AccelerometerData accel_data;
};

struct UltrasonicPacket {
  PacketHeader packet_header;
  UltrasonicSensorData sensor_data;
};
#pragma pack(pop)

namespace custom_prot {
  AuthPacket construct_auth_packet(AuthHeader auth_header);
  InputPacket construct_input_packet(InputData input_data);
  UltrasonicPacket construct_ultrasonic_packet(UltrasonicSensorData sensor_data);
  AccelerometerPacket construct_accelerometer_packet(AccelerometerData accel_data);

  AuthHeader auth_to_host_order(AuthHeader auth_header);
  AuthHeader auth_to_net_order(AuthHeader auth_header);

  UltrasonicSensorData ultrasonic_to_host_order(UltrasonicSensorData sensor_data);
  UltrasonicSensorData ultrasonic_to_net_order(UltrasonicSensorData sensor_data);

  AccelerometerData accelerometer_to_host_order(AccelerometerData accel_data);
  AccelerometerData accelerometer_to_net_order(AccelerometerData accel_data);
}
#endif
