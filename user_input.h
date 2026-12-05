#ifndef USER_INPUT_H
#define USER_INPUT_H
#include "Structs.h"
#include "raylib.h"
#include "graphics.h"
#include <stdint.h>

enum mouse{
    LEFT_PRESS,
    LEFT_HOLD,
    RIGHT_HOLD,
    SCROLL_UP
};
void init_user_input();
uint8_t get_input(Core *core, Frame *frame);
uint8_t use_input(Core *core, Frame *frame);
uint8_t ispaused();
uint8_t isunpaussed();
uint8_t isstep();

#endif // USER_INPUT_H
