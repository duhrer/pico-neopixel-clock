#include <stdio.h>

#include "Adafruit_NeoPixel.hpp"

#include "state.hpp"
#include "infrared.hpp"

#include "drawing/colours.hpp"
#include "drawing/draw_buffer.hpp"

#include "animation.hpp"

// Test animations
// #include "animations/light_check.hpp"
// #include "animations/cartesian_vertical_fill.hpp"
// #include "animations/cartesian_horizontal_fill.hpp"

#include "animations/cartesian_blended_colours.hpp"
#include "animations/cartesian_horizontal_rainbow.hpp"
// #include "animations/cartesian_vertical_rainbow.hpp"
#include "animations/cartesian_horizontal_stripes.hpp"


#include "effects/inward_wormhole.hpp"
#include "effects/outward_wormhole.hpp"
#include "effects/horizontal_wipe.hpp"
#include "effects/vertical_wipe.hpp"

#include "animations/pause.hpp"

struct State state = {
    .keep_running = true,
    .is_lit = true,
    .max_brightness = 50,
    .ms_between_ticks = 20, // Max 50 FPS

    .mono_colour_channels = { 0, 0, 255 },

    .colour_channel_buffer = { { 0, 0, 0 } }
};


Adafruit_NeoPixel neopixels = Adafruit_NeoPixel(TOTAL_NEOPIXELS, NEOPIXELS_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
    // Initialise lights
    neopixels.begin();
    neopixels.clear();
    neopixels.show();

    stdio_init_all();
}

int main() {
    // Delay on power on/reset to give time to put the unit into bootloader mode.
    sleep_ms(1000);

    setup();

    // LightCheckAnimation light_check_animation = LightCheckAnimation();

    // CartesianVerticalFillAnimation cartesian_vertical_fill_animation = CartesianVerticalFillAnimation();
    // CartesianHorizontalFillAnimation cartesian_horizontal_fill_animation = CartesianHorizontalFillAnimation();

    CartesianHorizontalStripesAnimation cartesian_horizontal_stripes_animation = CartesianHorizontalStripesAnimation();

    CartesianBlendedColoursAnimation cartesian_blended_colours_animation = CartesianBlendedColoursAnimation();

    CartesianBlendedColoursAnimation blended_red_green_animation = CartesianBlendedColoursAnimation(RED, GREEN);

    CartesianHorizontalRainbowAnimation cartesian_horizontal_rainbow_animation = CartesianHorizontalRainbowAnimation();
    // CartesianVerticalRainbowAnimation cartesian_vertical_rainbow_animation = CartesianVerticalRainbowAnimation();

    AnimationPlayer player = AnimationPlayer();

    // Effects
    InwardWormholeEffect inward_wormhole_effect = InwardWormholeEffect();
    OutwardWormholeEffect outward_wormhole_effect = OutwardWormholeEffect();
    HorizontalWipeEffect horizontal_wipe_effect = HorizontalWipeEffect();
    VerticalWipeEffect vertical_wipe_effect = VerticalWipeEffect();

    // Pauses
    PauseAnimation half_second_pause = PauseAnimation(0.5);

    player.addAnimation(&vertical_wipe_effect);
    player.addAnimation(&half_second_pause);
    player.addAnimation(&inward_wormhole_effect);
    player.addAnimation(&half_second_pause);
    player.addAnimation(&cartesian_horizontal_rainbow_animation);

    // player.addAnimation(&outward_wormhole_effect);
    // player.addAnimation(&cartesian_vertical_rainbow_animation);

    player.addAnimation(&horizontal_wipe_effect);
    player.addAnimation(&half_second_pause);
    player.addAnimation(&inward_wormhole_effect);
    player.addAnimation(&half_second_pause);
    player.addAnimation(&cartesian_blended_colours_animation);

    player.addAnimation(&vertical_wipe_effect);
    player.addAnimation(&half_second_pause);
    player.addAnimation(&inward_wormhole_effect);
    player.addAnimation(&half_second_pause);
    player.addAnimation(&cartesian_horizontal_stripes_animation);


    player.addAnimation(&horizontal_wipe_effect);
    player.addAnimation(&half_second_pause);
    player.addAnimation(&inward_wormhole_effect);
    player.addAnimation(&half_second_pause);
    player.addAnimation(&blended_red_green_animation);

    // player.addAnimation(&cartesian_horizontal_fill_animation);
    // player.addAnimation(&cartesian_vertical_fill_animation);
    // player.addAnimation(&light_check_animation);

    while (state.keep_running) {

        // TODO: drawing library for animated backgrounds

        // TODO: text drawing library

        // TODO: Read/set RTC

        if (state.is_lit) {
            // Update the current animation let it draw to the state's buffer.
            // If the player returns false, we're done.

            state.keep_running = player.process_tick(&state);

            // TODO: Invert the colour values to display the time.

            draw_buffer(&state, &neopixels);            
        }

        sleep_ms(state.ms_between_ticks);
    }

    neopixels.clear();
    neopixels.show();
}

