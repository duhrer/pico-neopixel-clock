#ifndef _EFFECTS_MIRRORED_WORMHOLE_
#define _EFFECTS_MIRRORED_WORMHOLE_

#include "../state.hpp"
#include "../animation.hpp"

class MirroredWormholeEffect : public Animation {
    private:
        int cycles = -1;
    public:
        MirroredWormholeEffect() : Animation(1, false) {}

        bool animate(struct State *state) override {
            cycles++;
            if (cycles < TOTAL_NEOPIXELS / 2) {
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
            state->colour_channel_buffer[cycles] = state->colour_channel_buffer[512-cycles];
            state->colour_channel_buffer[512-cycles] = to_swap;
        };
};

#endif /* _EFFECTS_MIRRORED_WORMHOLE_ */