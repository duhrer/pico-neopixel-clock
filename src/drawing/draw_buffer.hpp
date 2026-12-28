#ifndef _DRAW_BUFFER_H_
#define _DRAW_BUFFER_H_

#include "../common_constants.hpp"
#include "../state.hpp"
#include "colours.hpp"

#include "Adafruit_NeoPixel.hpp"

void draw_buffer(State* state, Adafruit_NeoPixel* neopixels) {
    for (int a = 0; a < TOTAL_NEOPIXELS; a++) {
        ColourChannels channels = state -> colour_channel_buffer[a];
        uint32_t colour = scaledColourFromChannels(state, channels);
        neopixels->setPixelColor(a, colour);
    }

    neopixels->show();
}

void fill_buffer(State* state, struct ColourChannels colour_channels) {
    for (int a = 0; a < TOTAL_NEOPIXELS; a++) {
        state->colour_channel_buffer[a] = colour_channels;
    }
}

void clear_buffer(State* state) {
    fill_buffer(state, BLACK);
}

/*
    The buffer rotation functions shift existing colours around rather than
    drawing new ones. They're meant to be used with powers of 2 (including one).
    Key notes for the values I have used:

    1. Shifts just one pixel, moves like a serpentine formation folded in on
       itself.
    2. A faster serpentine.
    4. An even faster but somewhat choppy serpentine.
    8. The column height for each unit.  Results in each row flipping every
       cycle as it shifts.
    16. Shift two column heights, so that the orientation is preserved.  Fast
        and smooth.

*/

void rotate_buffer_inwards(struct State *state) {
    ColourChannels zeroth_pixel_channels = state->colour_channel_buffer[0];
    for (int index = 0; index < TOTAL_NEOPIXELS - 1; index++) {
        state->colour_channel_buffer[index] = state->colour_channel_buffer[index + 1];
    }

    state->colour_channel_buffer[TOTAL_NEOPIXELS - 1] = zeroth_pixel_channels;
};

// TODO: Seems to be just smearing one end as it moves rather than actually rotating.
// Slightly more complicated version that can shift by multiple steps
void rotate_buffer_inwards(struct State *state, uint16_t steps) {
    // Save the first `steps` values.
    ColourChannels leading_pixels[steps];
    for (int index = 0; index < steps; index++) {
        leading_pixels[index] = state->colour_channel_buffer[index];
    }

    for (int pixel_shift_index = 0; pixel_shift_index < TOTAL_NEOPIXELS - steps; pixel_shift_index++) {
        state->colour_channel_buffer[pixel_shift_index] = state->colour_channel_buffer[pixel_shift_index + steps];
    }

    // Copy the saved values to the end of the array.
    for (int tail_fill_index = 0; tail_fill_index < steps ; tail_fill_index++) {
        int pixel_index = 511 - steps + tail_fill_index;
        state->colour_channel_buffer[pixel_index] = leading_pixels[tail_fill_index];
    }
};

// TODO: Just twitches and ends up with mono colour, fix after the above is working.
void rotate_buffer_outwards(struct State *state) {
    ColourChannels last_pixel_channels = state->colour_channel_buffer[TOTAL_NEOPIXELS - 1];
    for (int index = TOTAL_NEOPIXELS - 1; index > 0; index--) {
        state->colour_channel_buffer[index] = state->colour_channel_buffer[index - 1];
    }

    state->colour_channel_buffer[0] = last_pixel_channels;
}

// Slightly more complicated version that can shift by multiple steps
void rotate_buffer_outwards(struct State *state, uint16_t steps) {
    // Save the last `steps` values.
    ColourChannels trailing_pixels[steps];
    for (int index = 0; index < steps; index++) {
        int pixel_index = 511 - steps + index;
        trailing_pixels[index] = state->colour_channel_buffer[pixel_index];
    }

    for (int pixel_shift_index = TOTAL_NEOPIXELS - 1; pixel_shift_index > steps; pixel_shift_index--) {
        state->colour_channel_buffer[pixel_shift_index] = state->colour_channel_buffer[pixel_shift_index - steps];
    }

    // Copy the saved values to the beginning of the array.
    for (int head_fill_index = 0; head_fill_index < steps ; head_fill_index++) {
        state->colour_channel_buffer[head_fill_index] = trailing_pixels[head_fill_index];
    }
};

#endif /* _DRAW_BUFFER_H_ */
