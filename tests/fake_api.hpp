#pragma once

// Stands in for the 32blit firmware in the tests: buttons, a clock, audio
// channels and an in-memory file system for saves.

#include "32blit.hpp"

#include <map>
#include <string>

namespace fake {

// Clears buttons, files, channels and the clock. The runner calls it before
// each test.
void reset();

// Sets the held buttons for the next frame and works out `pressed` and
// `released` from the previous frame, like the firmware does.
void hold(uint32_t buttons);

// Clears the screen and gives it a new size. It is 128x128 after reset(), and
// set_screen_mode() keeps the size set here.
void set_screen_size(blit::Size size);

// The screen's RGB pixels.
const uint8_t *screen_pixels();

// The smallest box around everything drawn on the black screen.
blit::Rect drawn_area();

// The file the app was started with, as get_launch_path() gives it.
void launch(const std::string &path);

// Files written so far, by path.
std::map<std::string, std::string> &files();

}
