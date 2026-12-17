# Android

Games made with the game SDK also build as Android apps (APK for sideloading, AAB for the Play Store).
Nothing in your game changes. The [32blit SDK](https://sdk.chilichip.eu/setup/android/) has the Android
project; it adds touch controls and runs your game with SDL2.

<div class="grid" markdown>

![Chili Catch upright on a phone](assets/shots/android-portrait.png){ width="240" }

![Chili Catch sideways on a phone](assets/shots/android-landscape.png){ width="480" }

</div>

## Build

You need the Android SDK (Android Studio has it) and JDK 17+. Then, from the `android` folder of `32blit-sdk`:

```sh
cd 32blit-sdk/android
./gradlew assembleDebug -Pgame=../../my-game
adb install -r app/build/outputs/apk/debug/app-debug.apk
```

| From `metadata.yml` | In the app |
| --- | --- |
| `title` | App name |
| `version` | Version (`v1.2.3` is version code `10203`) |
| `icon.file` | Launcher icon, scaled up with sharp pixels |

All options (`appId`, `abis`, release signing, Play Store) are in the
[32blit SDK Android guide](https://sdk.chilichip.eu/setup/android/).

## How the SDK modules behave

| Module | On Android |
| --- | --- |
| [Input](input.md) | Touch buttons, a gamepad, or the back button (Menu). `just_pressed` and auto-repeat work the same. |
| [Save and high scores](save.md) | Saved in the app's private storage. Kept on update, removed on uninstall. |
| [Music and sound](audio.md) | Plays through the phone speaker or headphones. Pauses when the app goes to the background. |
| [Menu](menu.md), [Screens](screens.md), [Scenes](scenes.md), [Effects](effects.md) | Same as on the console. |
| RPG [player apps](rpg/players.md) | Not yet: they open a game file, and Android needs a file picker first. Build the RPG demo itself instead. |

## Build the demo game

This repo builds several games, so name the one you want:

```sh
cd 32blit-sdk/android
./gradlew assembleDebug \
  -Pgame=../../chili-game-sdk \
  -Ptarget=chili-demo \
  -Pmetadata=../../chili-game-sdk/examples/demo/metadata.yml \
  -PcmakeArgs=-DCHILI_GAME_SDK_EXAMPLES=ON
```

`CHILI_GAME_SDK_EXAMPLES` builds the tests, demos and players when the SDK is not the top-level CMake project.
It is on by default when it is.

CI builds the demo APK on every push. Get it from the run's **Artifacts** (`chili-demo-apk`).

## New games

[game-template](https://github.com/chili-chip/game-template) builds an APK in CI on every push and attaches one to each release.
