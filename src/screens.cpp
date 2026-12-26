#include "chili/screens.hpp"

#include "chili/fx.hpp"
#include "scroll.hpp"

#include <algorithm>

using namespace blit;

namespace chili {

// ---------------------------------------------------------------------------
// NameEntry

void NameEntry::start(const char *last) {
  bool ended = false;
  for(int i = 0; i < 3; i++) {
    char c = ended ? 0 : last[i];
    if(!c) ended = true;
    letters[i] = (c >= 'A' && c <= 'Z') ? c : 'A';
  }
  letters[3] = 0;
  pos = 0;
}

bool NameEntry::update(uint32_t pressed) {
  char &c = letters[pos];
  if(pressed & Button::DPAD_UP) {
    c = c >= 'Z' ? 'A' : c + 1;
    play_ui_sound(UiSound::change);
  }
  if(pressed & Button::DPAD_DOWN) {
    c = c <= 'A' ? 'Z' : c - 1;
    play_ui_sound(UiSound::change);
  }
  if((pressed & Button::DPAD_LEFT) && pos > 0) {
    pos--;
    play_ui_sound(UiSound::move);
  }
  if((pressed & Button::DPAD_RIGHT) && pos < 2) {
    pos++;
    play_ui_sound(UiSound::move);
  }
  if((pressed & Button::B) && pos > 0) {
    pos--;
    play_ui_sound(UiSound::back);
  }
  if(pressed & Button::A) {
    play_ui_sound(UiSound::select);
    if(pos < 2) {
      pos++;
      return false;
    }
    return true;
  }
  return false;
}

void NameEntry::render(Point center, uint32_t time) {
  for(int i = 0; i < 3; i++) {
    draw_letter(letters[i], Point(center.x + (i - 1) * 18, center.y), i == pos, time);
  }
}

void NameEntry::draw_letter(char letter, Point c, bool selected, uint32_t time) {
  char s[2] = {letter, 0};
  fx::big_text(s, c, 2, selected ? theme.accent : theme.text);
  if(!selected) return;
  int bob = (time / 200) & 1;
  screen.pen = theme.accent;
  screen.triangle(Point(c.x - 3, c.y - 9 - bob), Point(c.x + 3, c.y - 9 - bob), Point(c.x, c.y - 12 - bob));
  screen.triangle(Point(c.x - 3, c.y + 9 + bob), Point(c.x + 3, c.y + 9 + bob), Point(c.x, c.y + 12 + bob));
}

// ---------------------------------------------------------------------------
// TextScreen

TextScreen::TextScreen(const char *title, std::initializer_list<const char *> lines) : title(title), lines(lines) {}

bool TextScreen::update(uint32_t pressed) {
  if(pressed & (Button::A | Button::B | Button::MENU)) {
    play_ui_sound(UiSound::back);
    scroll = 0;
    return true;
  }
  // render() knows how many rows there are and stops at the last one
  if(pressed & Button::DPAD_UP) scroll--;
  if(pressed & Button::DPAD_DOWN) scroll++;
  return false;
}

void TextScreen::render(uint32_t time) {
  int w = screen.bounds.w;
  int h = screen.bounds.h;
  int cx = w / 2;

  bool small = h < 100;
  int header = small ? 13 : 26;  // the title, above the box
  int footer = small ? 10 : 18;  // "B: BACK", below it
  int pad = small ? 3 : 5;       // in the box, above and below the lines

  // As wide as the 128 px screen allows, or wider when a line needs it.
  int widest = 0;
  for(const char *l : lines) widest = std::max<int>(widest, screen.measure_text(l, minimal_font).w);
  int box_w = std::min(w - 12, std::max(116, widest + 8));

  std::vector<std::string> rows;
  for(const char *l : lines) {
    std::string wrapped = screen.wrap_text(l, box_w - 8, minimal_font);
    size_t from = 0, nl;
    while((nl = wrapped.find('\n', from)) != std::string::npos) {
      rows.push_back(wrapped.substr(from, nl - from));
      from = nl + 1;
    }
    rows.push_back(wrapped.substr(from));
  }

  int count = int(rows.size());
  int fit = std::max(1, std::min(count, (h - header - footer - pad * 2) / line_height));
  scroll = std::clamp(scroll, 0, std::max(0, count - fit));

  int box_h = fit * line_height + pad * 2;
  int page_h = std::min(h, std::max(128, header + box_h + footer));
  int top = (h - page_h) / 2;

  fx::big_text(title, Point(cx, top + (small ? 6 : 12)), small ? 1 : 2, theme.accent);
  Rect box(cx - box_w / 2, top + header, box_w, box_h);
  fx::panel(box);
  int y = box.y + pad + 1;
  for(int i = scroll; i < std::min(scroll + fit, count); i++) {
    fx::text(rows[i], Point(cx, y), theme.text, TextAlign::top_center);
    y += line_height;
  }
  draw_scroll_arrows(Rect(box.x + 2, box.y + 1, box.w - 4, box.h - 2), scroll > 0, scroll + fit < count);
  fx::text("B: BACK", Point(cx, top + page_h - (small ? 8 : 14)), theme.dim, TextAlign::top_center);
}

// ---------------------------------------------------------------------------
// ScoreTable

std::string ScoreTable::score_text(uint32_t score) const {
  return std::to_string(score);
}

void ScoreTable::draw_row(int place, const char *name, uint32_t score, Rect row, bool highlight, uint32_t time) {
  if(highlight) {
    Pen hl = theme.gold;
    hl.a = ((time / 250) & 1) ? 120 : 70;
    screen.pen = hl;
    screen.rectangle(row);
  }
  int y = row.y + (row.h - 7) / 2;
  fx::text(std::to_string(place + 1) + ".", Point(row.x + 4, y), theme.dim);
  if(!name) {
    fx::text("---", Point(row.x + 18, y), theme.dim);
    return;
  }
  Pen col = place == 0 ? theme.gold : theme.text;
  fx::text(name, Point(row.x + 18, y), col);
  fx::text(score_text(score), Point(row.x + row.w - 4, y), col, TextAlign::top_right);
}

}
