#ifndef _ANIMATIONS_CARTESIAN_HORIZONTAL_FILL_
#define _ANIMATIONS_CARTESIAN_HORIZONTAL_FILL_

#include <cstdlib>

#include "../common_constants.hpp"
#include "../state.hpp"
#include "../animation.hpp"
#include "../drawing/draw_buffer.hpp"
#include "../drawing/draw_cartesian.hpp"

class CartesianHorizontalFillAnimation : public Animation {
    // TODO: Make this ephemeral or otherwise remove it.
    private:
        int col_index = -1;
    public:
        bool animate(struct State *state) override {
            col_index++;
            if (col_index < 32) {
                draw(state);
                return true;
            }
            else {
                col_index = -1;
                return false;
            }
        };

        void draw(struct State *state)  override {
            fill_cartesian_column(state, col_index, scaleColourChannels(GREEN, 25));
            fill_cartesian_column(state, 15 - col_index, scaleColourChannels(GREEN, 25));
        };
};

#endif /* _ANIMATIONS_CARTESIAN_HORIZONTAL_FILL_ */