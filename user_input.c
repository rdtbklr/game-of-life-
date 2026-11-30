#include "user_input.h"


#define HOLD_TIMEOUT 0.25f
#define HOLD_DISPLACEMENT 20
enum mouse_state{
    INACTIVE    = 0,
    ACTIVE      = 0b00000001,
    CLICKED     = 0b00000010,
    HOLDING     = 0b00000100
};
#define get_state(var, state) (((var) & (state)) == (state))
#define delete_state(var, state) (var) = (var) & (~(state));
typedef struct Mouse_input{
    Vector2 start_position, current_position;
    double start_time,current_time;
    uint8_t state;
}Mouse;
static Mouse left_click;
static Mouse right_click;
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
        if((left_click.current_time - left_click.start_time) > HOLD_TIMEOUT || (displacement_smaller(left_click.start_position,left_click.current_position) == 0)){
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
        if((right_click.current_time - right_click.start_time) > HOLD_TIMEOUT || (displacement_smaller(right_click.start_position,right_click.current_position) == 0)){
            right_click.state |= HOLDING;
        }
    }
    if(IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)){
        delete_state(right_click.state, ACTIVE)
        if(! get_state(right_click.state, HOLDING)){
            right_click.state |= CLICKED;
        }
    }

    if(get_state(right_click.state, ACTIVE) && get_state(right_click.state, HOLDING)){
        Vector2 d = GetMouseDelta();
        frame->camera.target.x -= d.x / frame->camera.zoom;
        frame->camera.target.y -= d.y / frame->camera.zoom;
        flags |= CAMERA_MOVED;
    }
    return flags;
}