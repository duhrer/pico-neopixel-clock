#ifndef _ANIMATIONS_PAUSE_
#define _ANIMATIONS_PAUSE_

#include "../state.hpp"
#include "../animation.hpp"

class PauseAnimation : public Animation {
    private:
        int cycles = -1;
        double seconds_to_pause = 1.0;
    public:
        PauseAnimation(double to_pause) {
            this->seconds_to_pause = to_pause;
        };

        bool animate(struct State *state) override {
            cycles++;

            double time_elapsed = (state->ms_between_ticks * cycles)/1000.0;

            if (time_elapsed < seconds_to_pause) {
                return true;
            }
            else {
                cycles = -1;
                return false;
            }
        };

        void draw(struct State *state)  override {
        };
};

#endif /* _ANIMATIONS_PAUSE_ */