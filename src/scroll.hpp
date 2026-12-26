#pragma once

#include "32blit.hpp"
#include "chili/ui.hpp"

namespace chili {

// Small arrows inside the left edge of `r`: more rows above, more below.
inline void draw_scroll_arrows(blit::Rect r, bool above, bool below) {
  using blit::Point;
  using blit::screen;
  screen.pen = theme.accent;
  if(above) {
    screen.pixel(Point(r.x + 1, r.y + 1));
    screen.h_span(Point(r.x, r.y + 2), 3);
  }
  if(below) {
    screen.h_span(Point(r.x, r.y + r.h - 3), 3);
    screen.pixel(Point(r.x + 1, r.y + r.h - 2));
  }
}

}
