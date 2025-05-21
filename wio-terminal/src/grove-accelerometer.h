#ifndef G_ACC
#define G_ACC

namespace grove_accel {
    void initial();
    void serial_print_accel();

    struct Data {
        int8_t x_axis;
        int8_t y_axis;
        int8_t z_axis;
        float x_gforce;
        float y_gforce;
        float z_gforce;
  };

  grove_accel::Data get_accel_data();

  void send_accel_data();

}

#endif