#ifndef GRAPHICS_H
#define GRAPHICS_H
#include "game_of_life_computing.h"
#include "memory_management.h"
#include "Structs.h"
#include <immintrin.h>


void fetch_blocks(Frame *frame,Core *core, size_t size);
void print_frame(Frame *frame);
void print_block_camera(g_block *block,Color alive_cell,size_t cell_size);
void print_block(g_block *block,uint64_t start_x,uint64_t start_y,uint8_t cell_size);
Frame init_frame(Color alive_cell_color, Color Dead_cell_color, int cell_size, uint64_t size, uint64_t window_size_x, uint64_t window_size_y);
Camera2D init_camera(float x, float y);
void update_frame_size(Frame *frame,uint64_t new_width, uint64_t new_height);
void update_block_texture(g_block *block,Color alive_cell,Color dead_cell);


#endif // GRAPHICS_H
