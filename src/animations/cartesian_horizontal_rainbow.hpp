#ifndef _ANIMATIONS_CARTESIAN_HORIZONTAL_RAINBOW_
#define _ANIMATIONS_CARTESIAN_HORIZONTAL_RAINBOW_

#include <math.h>

#include "../state.hpp"
#include "../animation.hpp"
#include "../drawing/draw_buffer.hpp"
#include "../drawing/draw_cartesian.hpp"

class CartesianHorizontalRainbowAnimation : public Animation {
    private:
        int row = -1;
    public:
        bool animate(struct State *state) override {
            row++;
            if (row < 16) {
                draw(state);
                return true;
            }
            else {
                row = -1;
                return false;
            }
        };

        void draw(struct State *state)  override {
            if (row == 0) {
                clear_buffer(state);
            }

            ColourChannels colour_channels;
            switch(row) {
                case 0:
                case 1:
                case 2:
                    colour_channels = RED;
                    break;
                case 3:
                case 4:
                    colour_channels = ORANGE;
                    break;
                case 5:
                case 6:
                    colour_channels = YELLOW;
                    break;
                case 7:
                case 8:
                    colour_channels = GREEN;
                    break;
                case 9:
                case 10:
                    colour_channels = BLUE;
                    break;
                case 11:
                case 12:
                    colour_channels = INDIGO;
                    break;
                case 13:
                case 14:
                case 15:
                    colour_channels = VIOLET;
                    break;
            }

            fill_cartesian_row(state, row, colour_channels);
        };
};

#endif /* _ANIMATIONS_CARTESIAN_HORIZONTAL_RAINBOW_ */