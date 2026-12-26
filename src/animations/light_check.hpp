#ifndef _ANIMATIONS_LIGHT_CHECK_
#define _ANIMATIONS_LIGHT_CHECK_

#include <cstdlib>

#include "../common_constants.hpp"
#include "../state.hpp"
#include "../animation.hpp"
#include "../drawing/draw_buffer.hpp"

class LightCheckAnimation : public Animation {
    private:
        int pixel_index = -1;
    public:
        LightCheckAnimation() : Animation(1, true) { }

        bool animate(struct State *state) override {
            pixel_index = pixel_index + 1;
            if (pixel_index < (TOTAL_NEOPIXELS/2)) {
                draw(state);
                return true;
            }
            else {
                pixel_index = -1;
                return false;
            }
        };

        void draw(struct State *state)  override {
            if (pixel_index == 0) {
                clear_buffer(state);
            }

            state->colour_channel_buffer[pixel_index] = state->mono_colour_channels;
            state->colour_channel_buffer[TOTAL_NEOPIXELS - pixel_index] = state->mono_colour_channels;
        };
};

#endif /* _ANIMATIONS_LIGHT_CHECK_ */