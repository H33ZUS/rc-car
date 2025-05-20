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
    Heartbeat = 3,
    TimestampSync = 4,
    SpeedModeSwitch = 5,
    Wifi = 6,
    Accelerometer = 7,

} DataType;

typedef struct _PacketHeader {
    uint8_t type;
    uint32_t timestamp;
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

enum SpeedModeData {
  Slow,
  Medium,
  Fast,
  last,
};

struct WifiData {
  uint32_t dbm;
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

struct HeartbeatPacket {
  PacketHeader packet_header;
};

struct SpeedModePacket {
  PacketHeader packet_header;
  uint8_t speed_mode_data;
};

struct WifiPacket {
  PacketHeader packet_header;
  WifiData wifi_data;
};

#pragma pack(pop)

namespace custom_prot {
  AuthPacket construct_auth_packet(AuthHeader auth_header);
  InputPacket construct_input_packet(InputData input_data);
  UltrasonicPacket construct_ultrasonic_packet(UltrasonicSensorData sensor_data);
  AccelerometerPacket construct_accelerometer_packet(AccelerometerData accel_data);
  SpeedModePacket construct_speed_mode_packet(SpeedModeData speed_mode_data);
  WifiPacket construct_wifi_packet(WifiData wifi_data);

  AuthHeader auth_to_host_order(AuthHeader auth_header);
  AuthHeader auth_to_net_order(AuthHeader auth_header);

  UltrasonicSensorData ultrasonic_to_host_order(UltrasonicSensorData sensor_data);
  UltrasonicSensorData ultrasonic_to_net_order(UltrasonicSensorData sensor_data);

  HeartbeatPacket construct_heartbeat_packet();
  WifiData wifi_to_host_order(WifiData wifi_data);
  WifiData wifi_to_net_order(WifiData wifi_data);

  AccelerometerData accelerometer_to_host_order(AccelerometerData accel_data);
  AccelerometerData accelerometer_to_net_order(AccelerometerData accel_data);
}
#endif
