#include "rob_protocol.h"

#include "quantum.h"
#include "qp.h"
#include "split_util.h"

extern void wedding_set_days_remaining(uint16_t days);
extern void wedding_refresh_display(void);

#ifndef LCD_OFFSET_X
#    define LCD_OFFSET_X 52
#endif

#ifndef LCD_OFFSET_Y
#    define LCD_OFFSET_Y 40
#endif

#define ROB_PACKET_WEDDING_DAYS 'W'

void rob_protocol_receive(uint8_t *data, uint8_t length) {
    if (length < 1) {
        return;
    }

    switch (data[0]) {
        case ROB_PACKET_WEDDING_DAYS:
            if (length < 3) {
                return;
            }

            wedding_set_days_remaining(((uint16_t)data[1] << 8) | data[2]);

            if (!is_keyboard_left()) {
				wedding_refresh_display();
			}
            break;

        default:
            break;
    }
}