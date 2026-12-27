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

        ColourChannels colour1 = RED;
        ColourChannels colour2 = BLUE;
    public:
        CartesianBlendedColoursAnimation() {}

        CartesianBlendedColoursAnimation(ColourChannels colour_channels1, ColourChannels colour_channels2) {
            this->colour1 = colour_channels1;
            this->colour2 = colour_channels2;
        }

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

            ColourChannels column_colour = scaleColourChannels(colour1, column*100 / 32);

            for (int row = 0; row < 16; row++) {
                ColourChannels row_colour = scaleColourChannels(colour2, row*100/16);

                ColourChannels mixed_colour = mixChannelColours(column_colour, row_colour, AVERAGE_COLOURS);
                draw_cartesian_pixel(state, column, row, mixed_colour);
            }
        };
};

#endif /* _ANIMATIONS_CARTESIAN_BLENDED_COLOURS_ */