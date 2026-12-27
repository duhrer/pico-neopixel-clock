#ifndef _EFFECTS_HORIZONTAL_WIPE_
#define _EFFECTS_HORIZONTAL_WIPE_

#include "../state.hpp"
#include "../animation.hpp"
#include "../drawing/draw_cartesian.hpp"

enum HorizontalWipeDirection { LEFT, RIGHT };

class HorizontalWipeEffect : public Animation {
    private:
        int cycles = -1;
        enum HorizontalWipeDirection direction = RIGHT;
        
        ColourChannels colour = BLACK;
    public:
        bool animate(struct State *state) override {
            cycles++;
            if (cycles < 32) {
                draw(state);
                return true;
            }
            else {
                cycles = -1;
                return false;
            }
        };

        void draw(struct State *state)  override {
            int col_index = direction == RIGHT ? cycles :  15 - cycles;

            fill_cartesian_column(state, col_index, colour);
        };
};

#endif /* _EFFECTS_HORIZONTAL_WIPE_ */