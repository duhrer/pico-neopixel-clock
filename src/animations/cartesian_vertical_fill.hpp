#ifndef _ANIMATIONS_CARTESIAN_VERTICAL_FILL_
#define _ANIMATIONS_CARTESIAN_VERTICAL_FILL_

#include <math.h>

#include "../state.hpp"
#include "../animation.hpp"
#include "../drawing/draw_buffer.hpp"
#include "../drawing/draw_cartesian.hpp"

class CartesianVerticalFillAnimation : public Animation {
    // TODO: Make this ephemeral or otherwise remove it.
    private:
        int cycles = 0;
    public:
        bool animate(struct State *state) override {
            cycles++;
            if (cycles < 360) {
                draw(state);
                return true;
            }
            else {
                cycles = 0;
                return false;
            }
        };

        void draw(struct State *state)  override {
            double radians = cycles * (M_PI / 180);

            int row_index = sin(radians) * 15;

            fill_cartesian_row(state, row_index, scaleColourChannels(RED, 25), SUM_COLOURS);
        };
};

#endif /* _ANIMATIONS_CARTESIAN_VERTICAL_FILL_ */