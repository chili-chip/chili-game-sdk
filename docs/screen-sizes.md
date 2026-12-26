# Screen sizes

The console SDK has [30 retro resolutions](https://sdk.chilichip.eu/guides/resolutions/), from 64x64 to 640x480. The game SDK's menus, screens and text box work at all of them. Pick one in `init()`:

```cpp
void init() {
  set_screen_mode(Resolution::r160x120);
}
```

<div class="gallery" markdown>

![Title menu at 160x120](assets/shots/menu-160x120.png)
![Help page at 160x120](assets/shots/text-screen-160x120.png)
![Pause menu at 160x120](assets/shots/pause-160x120.png)

</div>

The same game at 320x180, for a PC or a phone:

![Title menu at 320x180, in the middle of the screen](assets/shots/menu-320x180.png)

## What each part does

| Part | On a bigger screen | On a smaller screen |
| --- | --- | --- |
| [Menu](menu.md) | You choose where it goes | Scrolls when the rows do not fit in the area you give it |
| [Text screen](screens.md#text-screen) | Sits in the middle | Lines wrap, up/down scrolls. Under 100 px high, the title and gaps shrink |
| [Name entry](screens.md#name-entry), [score table](screens.md#score-table) | You choose where they go | The same |
| [Text box](dialogue.md) | As wide as the screen, so more text fits on a page | Text wraps sooner. Choices may cover the text |
| [Effects](effects.md) | `dim` covers the whole screen, `big_text` can be as long as you like | The same |
| [RPG world](rpg/maps.md#the-camera) | Shows more of the map. A small room sits in the middle | The camera follows the player |
| RPG bag and quests | Sit in the middle | The bag shows fewer rows and scrolls |

!!! note "Letters stay the same size"
    Text is 8 px high at every resolution. On a big screen it looks smaller, so use `fx::big_text` for titles.

## Lay out your own screens

Do not write `64` for the middle of the screen. Use `screen.bounds`, or `fx::centered()` for a box in the middle:

```cpp
Rect box = fx::centered(Size(80, 58));
fx::dim(140);
fx::panel(box);
fx::big_text("PAUSED", Point(box.x + box.w / 2, box.y + 11), 2, chili::theme.text);
pause_menu.render(Rect(box.x + 6, box.y + 24, 68, 30));
```

| Place | Write |
| --- | --- |
| Middle of the screen | `screen.bounds.w / 2` |
| A box in the middle | `fx::centered(Size(w, h))` |
| Right edge | `screen.bounds.w - 4`, with `TextAlign::top_right` |
| Bottom line | `screen.bounds.h - 10` |

[Chili Catch](demo.md) is laid out this way. It works on any screen that is 120 px high or more.

!!! warning "Set the screen mode first"
    `TextBox::say()` wraps the text to the width of the screen. Call `set_screen_mode()` before it.
