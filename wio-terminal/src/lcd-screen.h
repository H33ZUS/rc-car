#ifndef LCD_H
#define LCD_H

#include"TFT_eSPI.h"

namespace lcd {
  void init_display();

  // Internally we keep track of where to draw to avoid overlaps, needs to be reset each 'frame' -
  // otherwise we will encounter overlaps
  void reset_drawing_offsets();

  void set_text_size(int size);

  void wifi_strength_colour(int connection);
  
  void write_label_screen(const char* label, const char* value);
  void write_label_screen(const __FlashStringHelper* label, const char* value);
  void write_label_screen(const __FlashStringHelper* label, const __FlashStringHelper* value);

  void write_screen(const char* str, bool same_line = false);
  void write_screen(const __FlashStringHelper* str, bool same_line = false);
  void write_screen(const __FlashStringHelper* str, int x, int y);

  typedef enum connection {
      good = 1,
      ok = 2,
      bad = 3,
  } connection;
}

#endif
