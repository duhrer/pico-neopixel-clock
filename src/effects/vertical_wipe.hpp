#ifndef _EFFECTS_VERTICAL_WIPE_
#define _EFFECTS_VERTICAL_WIPE_

#include <math.h>

#include "../state.hpp"
#include "../animation.hpp"
#include "../drawing/draw_cartesian.hpp"

enum VerticalWipeDirection { UP, DOWN };

class VerticalWipeEffect : public Animation {
    private:
        int cycles = -1;
        enum VerticalWipeDirection direction = DOWN;
        
        ColourChannels colour = BLACK;
    public:
        bool animate(struct State *state) override {
            cycles++;
            if (cycles < 16) {
                draw(state);
                return true;
            }
            else {
                cycles = -1;
                return false;
            }
        };

        void draw(struct State *state)  override {
            int row_index = direction == DOWN ? 15 - cycles : cycles;

            fill_cartesian_row(state, row_index, colour);
        };
};

#endif /* _EFFECTS_VERTICAL_WIPE_ */