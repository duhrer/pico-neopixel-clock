#ifndef _ANIMATIONS_TEXT_SCROLLING_
#define _ANIMATIONS_TEXT_SCROLLING_

#include "../state.hpp"
#include "../animation.hpp"
#include "../drawing/draw_buffer.hpp"
#include "../drawing/draw_cartesian.hpp"

enum TextScrollDirection { SCROLL_RIGHT, SCROLL_DOWN, SCROLL_LEFT, SCROLL_UP };

static uint8_t text_bitmap[16][32] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 1, 0, 0, 1, 0, 0, 1, 1, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0 },
    { 0, 0, 1, 0, 0, 1, 0, 0, 1, 1, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0 },
    { 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0 },
    { 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0 },
    { 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0 },
    { 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0 },
    { 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0 },
    { 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0 },
    { 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0 },
    { 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0 },
    { 0, 0, 1, 0, 0, 1, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 0, 0 },
    { 0, 0, 1, 0, 0, 1, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 0, 0, 0, 1, 1, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

class TextScrollingAnimation : public Animation {
    private:
        int cycles = -1;

        ColourChannels foreground = WHITE;
        ColourChannels background = BLACK;
    public:
        enum TextScrollDirection direction = SCROLL_RIGHT;

        TextScrollingAnimation() : Animation(10,false) {}
        bool animate(struct State *state) override {
            cycles++;

            int limit = (direction == SCROLL_LEFT || direction == SCROLL_RIGHT) ? 32 : 16;
            if (cycles < limit) {
                draw(state);
                return true;
            }
            else {
                cycles = -1;
                return false;
            }
        };

        void draw(struct State *state)  override {
            clear_buffer(state);

            // Scrolling in from the right
            if (direction == SCROLL_RIGHT) {
                for (int row = 0; row < 16; row++) {
                    for (int buffer_col = 32 - cycles; buffer_col < 32; buffer_col++) {
                        int bitmap_col = (buffer_col + cycles) % 32;
                        ColourChannels colour = text_bitmap[row][bitmap_col] ? foreground : background;

                        draw_cartesian_pixel(state, buffer_col, 16 - row, colour);
                    }
                }
            }

            // Scrolling in from the left
            if (direction == SCROLL_LEFT) {
                for (int row = 0; row < 16; row++) {
                    for (int buffer_col = 0; buffer_col < 32; buffer_col++) {
                        // On our first cycle (0), the last column of the bitmap (31)
                        // should be drawn in column 0 of the buffer. On our
                        // second cycle, the last column of the bitmap (31) should be drawn in
                        // column 1, and column 30 of the bitmap should be drawn
                        // in column 0.
                        int bitmap_col = 31 - cycles + buffer_col;
                        if (bitmap_col < 32) {
                            ColourChannels colour = text_bitmap[row][bitmap_col] ? foreground : background;

                            draw_cartesian_pixel(state, buffer_col, 16 - row, colour);
                        }
                    }
                }
            }

            // Scrolling in from the top
            if (direction == SCROLL_DOWN) {
                for (int row = 0; row < 16; row++) {
                    // bitmap row should be 15 when the cartesian row is 0 and
                    // the cycle is 0. bitmap row should be 15 when the
                    // cartesian row is 1 and the cycle is 1.
                    int bitmap_row = 15 - cycles + row;
                    if (bitmap_row < 16) {
                        for (int col = 0; col < 32; col++) {
                            ColourChannels colour = text_bitmap[bitmap_row][col] ? foreground : background;

                            draw_cartesian_pixel(state, col, 16 - row, colour);
                        }
                    }
                }
            }

            // Scrolling in from the bottom
            if (direction == SCROLL_UP) {
                for (int row = 15 - cycles; row < 16; row++) {
                    int bitmap_row = row - 15 + cycles;
                    for (int col = 0; col < 32; col++) {
                        ColourChannels colour = text_bitmap[bitmap_row][col] ? foreground : background;

                        draw_cartesian_pixel(state, col, 16 - row, colour);
                    }
                }
            }
        };
};

#endif /* _ANIMATIONS_TEXT_SCROLLING_ */