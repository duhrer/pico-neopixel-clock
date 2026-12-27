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

void rotate_buffer_inwards(struct State *state) {
    ColourChannels zeroth_pixel_channels = state->colour_channel_buffer[0];
    for (int index = 0; index < TOTAL_NEOPIXELS - 1; index++) {
        state->colour_channel_buffer[index] = state->colour_channel_buffer[index + 1];
    }

    state->colour_channel_buffer[TOTAL_NEOPIXELS - 1] = zeroth_pixel_channels;
};

void rotate_buffer_outwards(struct State *state) {
    ColourChannels last_pixel_channels = state->colour_channel_buffer[TOTAL_NEOPIXELS - 1];
    for (int index = TOTAL_NEOPIXELS - 1; index > 0; index--) {
        state->colour_channel_buffer[index] = state->colour_channel_buffer[index - 1];
    }

    state->colour_channel_buffer[0] = last_pixel_channels;
}

#endif /* _DRAW_BUFFER_H_ */
