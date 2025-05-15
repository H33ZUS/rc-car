#include "lcd-screen.h"
#include "WString.h"
#include"TFT_eSPI.h"

#define START_Y_OFFSET 40
#define START_X_OFFSET 10
#define X_VALUE_SPACING 150
#define Y_VALUE_SPACING 20

namespace lcd {
    namespace internal {
        TFT_eSPI tft;
        int x_offset = START_X_OFFSET, y_offset = START_Y_OFFSET;
    }
    
    void init_display() {
        internal::tft.begin();

        // Makes sure the display is horizontal, aligned with buttons
        internal::tft.setRotation(3);

        internal::tft.fillScreen(TFT_BLACK);
        lcd::set_text_size(2);
        digitalWrite(LCD_BACKLIGHT, HIGH);
    }

    void wifi_strength_colour(int connection) {

        switch (connection) {
            case lcd::connection::good:
            internal::tft.fillScreen(TFT_GREEN);
            break;

            case lcd::connection::ok:
            internal::tft.fillScreen(TFT_YELLOW);
            break;

            case lcd::connection::bad:
            internal::tft.fillScreen(TFT_RED);
            break;
        }

    }

    // Should be called after the last item has been drawn
    void reset_drawing_offsets() {
        internal::x_offset = START_X_OFFSET;
        internal::y_offset = START_Y_OFFSET;  
    }

    void set_text_size(int size) {
        internal::tft.setTextSize(size);
    }

    void write_screen(const char* str, bool same_line) {
        lcd::write_screen((__FlashStringHelper*)str, same_line);
    }

    void write_screen(const __FlashStringHelper* str, bool same_line ) {
        lcd::write_screen((__FlashStringHelper*)(str), internal::x_offset, internal::y_offset);
        if (!same_line) {
          internal::y_offset += Y_VALUE_SPACING;
        }
    }

    void write_screen(const __FlashStringHelper* str, int x, int y) {
        internal::tft.setCursor(x,  y);
        internal::tft.print(str);
    }

    void write_label_screen(const char* label, const char* value) {
        lcd::write_label_screen((__FlashStringHelper*)(label), value);
    }

    void write_label_screen(const __FlashStringHelper* label, const char* value) {
        lcd::write_label_screen(label, (__FlashStringHelper*)(value));
    }

    void write_label_screen(const __FlashStringHelper* label, const __FlashStringHelper* value) {
        int old_x = internal::x_offset;

        // This produces a string that looks like 'label value'
        write_screen(label, true);
        internal::x_offset += X_VALUE_SPACING;
        lcd:: write_screen(value);
        internal::x_offset = old_x;
    } 
}
