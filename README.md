# Pico Neopixel Clock

This repository contains code to create a neopixel clock using a Raspberry Pi
Pico (2) or compatible chip.  Also uses a real-time clock and battery for more
accurate timing than the pico can manage on its own (and to preserve the current
time on a reset).


## Hardware Requirements

1. A microcontroller that uses a Pico or Pico 2 chip.
2. Two 8x32 pixel panels [like these](https://nl.aliexpress.com/item/1005003900118072.html)
3. A DS3231 RTC module such as the one provided by [this Waveshare unit](https://www.tinytronics.nl/nl/sensoren/tijd/waveshare-precisie-rtc-module-ds3231-voor-raspberry-pi-pico).


## Software Requirements

I currently run builds in a docker container created using the `Dockerfile`
found in the root of this repository, which itself comes from [the template
repository from which this project was
created](https://github.com/lichen-community-systems/pi-pico-project-template).

From the root of the repository, build the container using a command like:

```
podman build --tag pico-sdk .
```

You can then use commands like the following:

```
mkdir -p build
cd build
distrobox enter pico-sdk
cmake ..
make -j16
```

Once you've created binaries, flash them to a microcontroller by putting it in
bootsel mode. For the initial flash, you will need to hold the bootsel button on
the board and either reset or power cycle it.

Once the microcontroller is in bootsel mode, it will show up as a USB drive.
Copy the `.uf2` binary onto the drive, it will restart and load the binary.

The binary built here adds support for entering bootsel mode by double-tapping
the "reset" button, so for additional updates you have that option.


## Actually Using the Thing

TODO: Details on setting the time

details on setting any modes

## License

This repository is distributed under the BSD-3 license.
