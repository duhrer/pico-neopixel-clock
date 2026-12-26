#ifndef _ANIMATIONS_CARTESIAN_VERTICAL_RAINBOW_
#define _ANIMATIONS_CARTESIAN_VERTICAL_RAINBOW_

#include <math.h>

#include "../state.hpp"
#include "../animation.hpp"
#include "../drawing/draw_buffer.hpp"
#include "../drawing/draw_cartesian.hpp"

class CartesianVerticalRainbowAnimation : public Animation {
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

            ColourChannels colour_channels;
            switch(column) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                    colour_channels = RED;
                    break;
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                    colour_channels = ORANGE;
                    break;
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                    colour_channels = YELLOW;
                    break;
                case 15:
                case 16:
                case 17:
                case 18:
                case 19:
                    colour_channels = GREEN;
                    break;
                case 20:
                case 21:
                case 22:
                case 23:
                case 24:
                    colour_channels = BLUE;
                    break;
                case 25:
                case 26:
                case 27:
                case 28:
                    colour_channels = INDIGO;
                    break;
                case 29:
                case 30:
                case 31:
                    colour_channels = VIOLET;
                    break;
            }

            fill_cartesian_column(state, column, colour_channels);
        };
};

#endif /* _ANIMATIONS_CARTESIAN_VERTICAL_RAINBOW_ */