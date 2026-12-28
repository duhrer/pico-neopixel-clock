#ifndef _EFFECTS_OUTWARD_WORMHOLE_
#define _EFFECTS_OUTWARD_WORMHOLE_

#include <math.h>

#include "../state.hpp"
#include "../animation.hpp"
#include "../drawing/draw_buffer.hpp"

class OutwardWormholeEffect : public Animation {
    private:
        int cycles = -1;
    public:
        int steps = 2;

        OutwardWormholeEffect(): Animation(3, false) {}

        bool animate(struct State *state) override {
            cycles++;
            if (cycles < TOTAL_NEOPIXELS/steps) {
                draw(state);
                return true;
            }
            else {
                cycles = -1;
                return false;
            }
        };

        void draw(struct State *state)  override {
            rotate_buffer_outwards(state, steps);
        };
};

#endif /* _EFFECTS_OUTWARD_WORMHOLE_ */