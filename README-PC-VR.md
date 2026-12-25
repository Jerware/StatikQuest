# Statik on PC VR

Start **Play Statik VR.bat** at the repository or PC package root. Its Windows
settings window follows AstroQuest's layout, adapted exclusively for Statik.

## Headset setup

For a Quest, connect Virtual Desktop to this PC and use VDXR as its OpenXR
runtime. For an Index or another SteamVR headset, start SteamVR and select it as
your OpenXR runtime. Other PC OpenXR runtimes use the same path. The launcher
does not change system/runtime settings. There is no standalone Quest app.

Statik's rendering cadence is game-controlled. A desktop startup check is not
physical-headset verification.

Connect your DualSense/DualShock to the PC itself, not the headset, so the
emulator receives its motion sensors and touchpad. Disable Steam Input for any
Steam shortcut. Where supported, Virtual Desktop can forward hand tracking to
place the gamepad; without tracked position, shared VR code provides a fixed
position.

Without a PlayStation controller, the headset's controllers stand in for one,
the right one as the controller in the game: sticks, triggers (L2/R2), grips
(L1/R1) and A/B/X/Y (cross/square/circle/triangle) as they are; tap the left
Menu button for OPTIONS; hold it for the D-pad (left stick) and the touchpad
(right stick, clicked to press the pad); click both sticks to reset the view
and level the box the way the controller is held. Virtual Desktop opens its own
menu when Menu is held for a second or two: the left stick clicked in together
with A does the same as Menu, for as long as needed. An Index controller's
Menu is its left trackpad, pressed. A PC gamepad without motion sensors (an
Xbox controller) can play the buttons while the Touch controller still moves
the box. The layout follows JSHODAN's revive-psvr1-statik; a full playthrough
with it is unverified.

## Game

Use the CUSA06929 European **base game**: its extracted `eboot.bin`, its folder,
or a compatible unencrypted `.pkg`. Other games/regions and update-only packages
are rejected. PkgTool is required only for package extraction; `.iso` files are
not supported by the launcher.

If no game is found, the launcher shows **Where is the game?** Choose **Show
where it is...** to select `eboot.bin` or a `.pkg`, or place your copy in the
`games` folder and choose **Look again**. Once a game is found, this setup window
is skipped on subsequent starts, following AstroQuest's flow.

The extractor uses a separate temporary folder and validates the game's metadata
before installation. It never overwrites an existing installation. Failure or
cancellation retains partial files/logs, and the original package is kept. Keep
installation paths short.

## Launcher settings

- **Console language**: Windows' language or a selected console language.
  Availability depends on your copy of the game.
- **Field of view**: 70–100 percent. PSVR is the conservative default;
  `fov_of=headset` uses the headset's reported view. Test eye alignment.
- **Desktop view**: stereo, single-eye spectator or combined-eye spectator,
  optionally cropping top/bottom to fill the window.
- **PS4 Pro mode**: on by default. Statik renders each eye at 1728×1944, as on
  a PS4 Pro, instead of 1392×1566. Untick to run it as on a base PS4.
- **Frame rate**: 90 fps by default, or 120 fps: Statik's own native modes.
  60 fps is as on PlayStation VR. Set the headset to 90 Hz for 90 fps, and to
  120 Hz for 60 fps and 120 fps (in Virtual Desktop, its frame rate setting).
  For 90 fps and 120 fps the launcher writes `deadlock\saved\config\ps4\engine.ini`
  in the game's folder; choosing 60 fps removes it. 120 fps needs a fast PC.
- **Show this window at every start**: untick to skip the menu next time.

There is no resolution slider. Upstream's resolution and frame-rate controls
patched Astro Bot and cannot override Statik. Old `resolution`, `fps`,
`dynamic`, `pace` and `real_time` settings are not applied.

Defaults are in `pc-vr/settings.txt`; your choices and game path are saved in
ignored `pc-vr/settings.local.txt`, leaving the tracked template unchanged.
Advanced shared tracking/sharpening/pause settings are in that template.
`headset=0` provides desktop preview with synthetic tracking, not a headset test.

## Saves and testing

The playable emulator is `pc-vr/shadps4.exe`; its profile, logs and caches are
under `pc-vr/user`, with saves under `user/home`. Updating the executable preserves
the profile. Used play folders contain private data: do not upload them as a
release package.

Most levels have been tested, but not all. The current build has passed a headset
play test; full-game completion and broad hardware compatibility remain unverified.

When testing your setup, check stereo depth/eye alignment, head and controller
tracking, recentering, pause/menu overlays and effects in both eyes, sound, a
level transition, save/load and normal exit. Logs are in `pc-vr/user/log`; check
for private paths before sharing them, and never include games, modules or saves.
