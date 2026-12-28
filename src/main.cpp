#include <stdio.h>

#include "Adafruit_NeoPixel.hpp"

#include "state.hpp"
#include "infrared.hpp"

#include "drawing/colours.hpp"
#include "drawing/draw_buffer.hpp"

#include "animation.hpp"

#include "animations/cartesian_blended_colours.hpp"
#include "animations/cartesian_horizontal_rainbow.hpp"
#include "animations/cartesian_horizontal_stripes.hpp"

#include "animations/text_scrolling.hpp"

#include "effects/inward_wormhole.hpp"
#include "effects/outward_wormhole.hpp"
#include "effects/horizontal_wipe.hpp"
#include "effects/vertical_wipe.hpp"
#include "effects/mirrored_wormhole.hpp"

#include "animations/pause.hpp"

struct State state = {
    .keep_running = true,
    .is_lit = true,
    .max_brightness = 50,
    .ms_between_ticks = 5,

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


    // Animations
    CartesianHorizontalStripesAnimation cartesian_horizontal_stripes_animation = CartesianHorizontalStripesAnimation();
 
    // Red and blue are the default
    CartesianBlendedColoursAnimation blended_red_blue_animation = CartesianBlendedColoursAnimation();
    CartesianBlendedColoursAnimation blended_red_green_animation = CartesianBlendedColoursAnimation(RED, GREEN);
    CartesianBlendedColoursAnimation blended_green_blue_animation = CartesianBlendedColoursAnimation(GREEN, BLUE);
 
    CartesianHorizontalRainbowAnimation cartesian_horizontal_rainbow_animation = CartesianHorizontalRainbowAnimation();
    TextScrollingAnimation text_scrolling_animation = TextScrollingAnimation();
    text_scrolling_animation.direction = SCROLL_UP;
 
    // Effects
    InwardWormholeEffect inward_wormhole_effect = InwardWormholeEffect();
    OutwardWormholeEffect outward_wormhole_effect = OutwardWormholeEffect();
    HorizontalWipeEffect horizontal_wipe_effect = HorizontalWipeEffect();
    VerticalWipeEffect vertical_wipe_effect = VerticalWipeEffect();
    MirroredWormholeEffect mirrored_wormhole_effect = MirroredWormholeEffect();

    InwardWormholeEffect horizontal_wrap_effect = InwardWormholeEffect();
    horizontal_wrap_effect.steps = 32;

    InwardWormholeEffect trippy_wormhole_effect = InwardWormholeEffect();
    trippy_wormhole_effect.steps = 8;
    trippy_wormhole_effect.ticks_per_frame = 64;

    InwardWormholeEffect slow_inward_wormhole_effect = InwardWormholeEffect();
    slow_inward_wormhole_effect.ticks_per_frame = 9;
    slow_inward_wormhole_effect.steps = 1;

    // Pauses
    PauseAnimation half_second_pause = PauseAnimation(0.5);

    AnimationPlayer player = AnimationPlayer();

    player.addAnimation(&vertical_wipe_effect);
    player.addAnimation(&half_second_pause);
    player.addAnimation(&mirrored_wormhole_effect);
    player.addAnimation(&half_second_pause);
    player.addAnimation(&cartesian_horizontal_rainbow_animation);

    player.addAnimation(&horizontal_wipe_effect);
    player.addAnimation(&half_second_pause);
    player.addAnimation(&horizontal_wrap_effect);
    player.addAnimation(&half_second_pause);
    player.addAnimation(&blended_red_blue_animation);

    player.addAnimation(&vertical_wipe_effect);
    player.addAnimation(&half_second_pause);
    player.addAnimation(&slow_inward_wormhole_effect);
    player.addAnimation(&half_second_pause);
    player.addAnimation(&cartesian_horizontal_stripes_animation);

    player.addAnimation(&horizontal_wipe_effect);
    player.addAnimation(&half_second_pause);
    player.addAnimation(&trippy_wormhole_effect);
    player.addAnimation(&half_second_pause);
    player.addAnimation(&blended_red_green_animation);

    player.addAnimation(&horizontal_wipe_effect);
    player.addAnimation(&half_second_pause);
    player.addAnimation(&mirrored_wormhole_effect);
    player.addAnimation(&mirrored_wormhole_effect);
    player.addAnimation(&half_second_pause);
    player.addAnimation(&text_scrolling_animation);

    player.addAnimation(&horizontal_wipe_effect);
    player.addAnimation(&half_second_pause);
    player.addAnimation(&inward_wormhole_effect);
    player.addAnimation(&half_second_pause);
    player.addAnimation(&blended_green_blue_animation);


    while (state.keep_running) {
        if (state.is_lit) {
            // Update the current animation let it draw to the state's buffer.
            // If the player returns false, we're done.

            state.keep_running = player.process_tick(&state);

            draw_buffer(&state, &neopixels);            
        }

        sleep_ms(state.ms_between_ticks);
    }

    neopixels.clear();
    neopixels.show();
}

