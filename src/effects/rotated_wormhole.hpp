#ifndef _EFFECTS_ROTATED_WORMHOLE_
#define _EFFECTS_ROTATED_WORMHOLE_

#include "../state.hpp"
#include "../animation.hpp"

class RotatedWormholeEffect : public Animation {
    private:
        int cycles = -1;
    public:
        RotatedWormholeEffect() : Animation(1, false) {}

        bool animate(struct State *state) override {
            cycles++;
            if (cycles < TOTAL_NEOPIXELS) {
                draw(state);
                return true;
            }
            else {
                cycles = -1;
                return false;
            }
        };

        void draw(struct State *state)  override {
            ColourChannels to_swap = state->colour_channel_buffer[cycles];
            state->colour_channel_buffer[cycles] = state->colour_channel_buffer[511-cycles];
            state->colour_channel_buffer[(cycles + 256) % 512] = to_swap;
        };
};

#endif /* _EFFECTS_ROTATED_WORMHOLE_ */