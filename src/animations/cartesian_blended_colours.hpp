#ifndef _ANIMATIONS_CARTESIAN_BLENDED_COLOURS_
#define _ANIMATIONS_CARTESIAN_BLENDED_COLOURS_

#include <math.h>

#include "../state.hpp"
#include "../animation.hpp"
#include "../drawing/draw_buffer.hpp"
#include "../drawing/draw_cartesian.hpp"

class CartesianBlendedColoursAnimation : public Animation {
    private:
        int column = -1;
    public:
        bool animate(struct State *state) override {
            column++;
            if (column < 32) {
                draw(state);
                return true;
            }
            else {
                column = -1;
                return false;
            }
        };

        void draw(struct State *state)  override {
            if (column == 0) {
                clear_buffer(state);
            }

            for (int row = 0; row < 16; row++) {
                ColourChannels colour_channels = { (row * 16 ), 0, (column * 8 )};
                draw_cartesian_pixel(state, column, row, colour_channels);
            }
        };
};

#endif /* _ANIMATIONS_CARTESIAN_BLENDED_COLOURS_ */