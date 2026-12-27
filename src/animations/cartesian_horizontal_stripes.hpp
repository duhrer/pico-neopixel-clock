#ifndef _ANIMATIONS_CARTESIAN_HORIZONTAL_STRIPES_
#define _ANIMATIONS_CARTESIAN_HORIZONTAL_STRIPES_

#include <cstdlib>

#include "../state.hpp"
#include "../animation.hpp"
#include "../drawing/draw_buffer.hpp"
#include "../drawing/draw_cartesian.hpp"

class CartesianHorizontalStripesAnimation : public Animation {
    private:
        int row_index = -1;

        ColourChannels colour1;
        ColourChannels colour2;
    public:
        CartesianHorizontalStripesAnimation() {
            colour1 = BLACK;
            colour2 = WHITE;
        }

        CartesianHorizontalStripesAnimation(ColourChannels colour_channels1, ColourChannels colour_channels2) {
            this->colour1 = colour_channels1;
            this->colour2 = colour_channels2;
        }

        bool animate(struct State *state) override {
            row_index++;
            if (row_index < 16) {
                draw(state);
                return true;
            }
            else {
                row_index = -1;
                return false;
            }
        };

        void draw(struct State *state)  override {
            if (row_index == 0) {
                clear_buffer(state);
            }

            // Bands of four at 25% strength
            ColourChannels colour_channels = row_index % 8 < 4 ?  colour1 : colour2;
            fill_cartesian_row(state, row_index, scaleColourChannels(colour_channels, 25));
        };
};

#endif /* _ANIMATIONS_CARTESIAN_HORIZONTAL_STRIPES_ */