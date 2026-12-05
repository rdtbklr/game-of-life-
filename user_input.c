#include "user_input.h"


#define HOLD_TIMEOUT_MOUSE 0.25f
#define HOLD_TIMEOUT_KEYBOARD 0.5f
#define HOLD_DISPLACEMENT 20
#define get_state(var, state) (((var) & (state)) == (state))
#define delete_state(var, state) (var) = (var) & (~(state));
#define change_state(var, state) (var) = (var) ^ (state)
enum mouse_state{
    INACTIVE    = 0,
    ACTIVE      = 0b00000001,
    CLICKED     = 0b00000010,
    HOLDING     = 0b00000100
};
enum undefiened_keys{
    KEY_RIGHT_ARROW = 262,
    KEY_LEFT_ARROW = 263,
    KEY_DOWN_ARROW = 264,
    KEY_UP_ARROW = 265
};

enum keyboard_state{
    CTRL            = 0b00000001,
    SHIFT           = 0b00000010,
    PAUSED          = 0b00000100,
    STEP            = 0b00001000,
    LEFT_ARROW      = 0b00010000,
    RIGHT_ARROW     = 0b00100000
};
typedef struct Mouse_input{
    Vector2 start_position, current_position;
    double start_time,current_time;
    uint8_t state;
}Mouse;


static Mouse left_click;
static Mouse right_click;
static uint8_t keyboard;
void init_user_input(){
    left_click.state = INACTIVE;
    right_click.state = INACTIVE;
}
static inline uint8_t displacement_smaller(Vector2 x, Vector2 y){
    x.x -= y.x;
    x.y -= y.y;
    return (x.x * x.x + x.y * x.y) < (HOLD_DISPLACEMENT * HOLD_DISPLACEMENT);
}
uint8_t get_input(Core *core, Frame *frame){
    uint8_t flags = 0;
    //mouse part
    //left click
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        left_click.start_time = GetTime();
        left_click.current_time = GetTime();
        left_click.state = ACTIVE;
        left_click.start_position = GetMousePosition();
        left_click.current_position = GetMousePosition();
    }else if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
        left_click.current_position = GetMousePosition();
        left_click.current_time = GetTime();
        if((left_click.current_time - left_click.start_time) > HOLD_TIMEOUT_MOUSE || (displacement_smaller(left_click.start_position,left_click.current_position) == 0)){
            left_click.state |= HOLDING;
        }
    }
    if(IsMouseButtonReleased(MOUSE_BUTTON_LEFT)){
        delete_state(left_click.state, ACTIVE)
        if(! get_state(left_click.state, HOLDING)){
            left_click.state |= CLICKED;
        }
    }
    //right click
    if(IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)){
        right_click.start_time = GetTime();
        right_click.current_time = GetTime();
        right_click.state = ACTIVE;
        right_click.start_position = GetMousePosition();
        right_click.current_position = GetMousePosition();
    }else if(IsMouseButtonDown(MOUSE_BUTTON_RIGHT)){
        right_click.current_position = GetMousePosition();
        right_click.current_time = GetTime();
        if((right_click.current_time - right_click.start_time) > HOLD_TIMEOUT_MOUSE || (displacement_smaller(right_click.start_position,right_click.current_position) == 0)){
            right_click.state |= HOLDING;
        }
    }
    if(IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)){
        delete_state(right_click.state, ACTIVE)
        if(! get_state(right_click.state, HOLDING)){
            right_click.state |= CLICKED;
        }
    }
    //keyboard
    int keys = GetKeyPressed();
    while(keys != 0){
        switch (keys) {
        case KEY_P:
            change_state(keyboard, PAUSED);
            break;
        case KEY_SPACE:
            keyboard |= STEP;
            break;
        case LEFT_ARROW:
            break;
        default:
            printf("%d\n", keys);
            break;

        }
        keys = GetKeyPressed();
    }

}
uint8_t use_input(Core *core, Frame *frame){
    uint8_t flags =0;
    //mouse action
    if(get_state(right_click.state, ACTIVE) && get_state(right_click.state, HOLDING)){
        Vector2 d = GetMouseDelta();
        frame->camera.target.x -= d.x / frame->camera.zoom;
        frame->camera.target.y -= d.y / frame->camera.zoom;
        flags |= CAMERA_MOVED;
    }
    double temp = GetMouseWheelMove();
    if(temp != 0.0){
        frame->camera.zoom *= 1.0 + temp * 0.25;
        if(frame->camera.zoom < 1.0/16.0){
            frame->camera.zoom = 1.0/16.0;
        }else if(frame->camera.zoom > 4.0){
            frame->camera.zoom = 4.0;
        }
        flags |= CAMERA_MOVED;

    }
    return flags;
}
uint8_t ispaused(){
    if(get_state(keyboard, PAUSED)){
        isunpaussed();
        return 1;
    }
    return 0;
}
uint8_t isunpaussed(){
    static uint8_t flag = 0;
    if(flag == 1)
    {
        if(!get_state(keyboard, PAUSED)){
            flag = 0;
            return 1;
        }
    }else{
        if(get_state(keyboard, PAUSED)){
            flag = 1;
        }

    }
    return 0;
}
uint8_t isstep()
{
    static double start,current;
    static uint8_t flag = 0;
    if(flag != 1 && IsKeyDown(KEY_SPACE)){
        flag = 1;
        start = GetTime();
        current = GetTime();
    }else if(IsKeyDown(KEY_SPACE))
    {
        current = GetTime();
        if(current -  start > HOLD_TIMEOUT_KEYBOARD){
            return 1;
        }
    }else{
        flag = 0;
    }
    if(get_state(keyboard, STEP)){
        delete_state(keyboard,STEP)
            return 1;
    }
    return 0;
}