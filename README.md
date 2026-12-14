> [!IMPORTANT]
> This is an unofficial fork of melonDS DS that relies on functionality added in a fork of RetroArch called "RGB"etroArch to work properly. You can find RGBetroArch here: https://github.com/Ham-Berber/RGBetroArch

> [!TIP]
> If "Touch Mode" is set to "Auto", the movement of the square cursor on the emulated bottom screen / touch screen might be very laggy / choppy for you. I don't know why the "Auto" setting does that, but it is also like that for me in regular melonDS DS. Go to **"Main Menu --> Quick Menu --> Core Options --> Screen"** and set "Touch Mode" to "Pointer". Unbinding the Right Analog Stick (Right Thumbstick) in **"Main Menu --> Quick Menu --> Controls --> Port 1 Controls"** also works.

> [!WARNING]
> Updating the melonDS DS core through RetroArch's Online Updater
> may overwrite this modified core and remove its additional
> touch pad functionality.

# melonDS DS4

This is an unofficial fork of [melonDS DS](https://github.com/JesseTG/melonds-ds)
that adds many improvements and features to make playing DS games in RetroArch using a DualShock 4's or DualSense's touch pad more convenient.

!["Quick Menu --> Core Options --> Screen" Screenshot](docs/RetroArch_melonDS_DS_1.4.0-touch.1_2026-12-12_21_13_42.png)

!["Quick Menu --> Controls --> Port 1 Controls" Screenshot](docs/RetroArch_melonDS_DS_1.4.0-touch.1_2026-12-12_21_13_51.png)

# New, added features of this fork (short version)

- Clicking the touch pad button sends a tap / click (by default).
- Merely touching the touch pad does ***NOT*** send a tap / click (by default).
- You can also tap / click with L2 while "Touch Mode" is set to "Pointer". Useful for tapping and dragging or flicking. (previously there were issues).
- Two new buttons you can bind things to: "Touch Pad Finger Contact", and "Touch Pad Button Click".
- The touch pad is now mapped ONLY to the DS touch screen, rather than to both screens.
- You can fix the "aspect ratio" of the touch pad (OFF by default).
- You can now make the cursor appear only when your finger is physically touching the touch pad.

# New, added features of this fork (long version)

- **By default, clicking the touch pad button will now send a tap.** Originally, merely touching the touch pad in melonDS DS would send a tap to the emulated bottom screen / touch screen. Keeping your finger on the touch pad was like holding down the left mouse button. You are now free to position the cursor by moving your finger along the touch pad, and then click the touch pad button when you actually want to send a tap. If you want the old functionality back (which you might find preferable for games that require you to "tap" or "tap and flick" without really caring about *where* you tap and flick), go to **"Main Menu --> Quick Menu --> Controls --> Port 1 Controls"**, and map "Touch Pad Finger Contact" to "Touch Joystick", and unbind "Touch Pad Button Click".

- **By default, you can also press L2 (Left Trigger) to tap while "Touch Mode" is set to "Pointer".** Originally, there were issues using this input together with the touch pad (it would not work while the cursor was moving, or teleport, etc.). Those issues have been fixed. This feature is useful for games that often require you to drag the stylus around, like when a game asks you to "tap and drag" items around, or when drawing. Just hold the L2 button down with your left index finger, and use your right index finger on the touch pad. If you are left-handed, I recommend going to **"Main Menu --> Quick Menu --> Controls --> Port 1 Controls"**, and swapping the functions of L2 (Left Trigger) and R2 (Right Trigger).

- **Oh yeah, I guess the "Touch Pad Finger Contact", and "Touch Pad Button Click" buttons in "Main Menu --> Quick Menu --> Controls --> Port 1 Controls" are new.** You could conceivably bind those to whatever you want, like if you wanted touch pad finger contact to output the "A" button, and a touch pad click to output the "B" button, you could do that. Idk why you would want to do that, but you could. Lol. At the moment, these buttons are only exposed for remapping within melonds-ds4. They don't appear in **"Settings --> Input --> RetroPad Binds --> Port 1 Controls"**, or in the **"Main Menu --> Quick Menu --> Controls --> Port 1 Controls"** of other cores.

- **The touch pad is now always mapped precisely to only the emulated bottom screen / touch screen**. Previously, it was mapped to both the top and bottom screen, such that in the Top/Bottom layout, the top half of the touch pad being unusable, and in the Left/Right layout, the left half of the touch pad was unusable, and so on. Now the entire touch pad is always usable. This works for every layout, regardless of the size of the "Screen Gap" setting, or "Hybrid/Largescreen" ratio setting.

- **There is now also a toggleable option to preserve the "aspect ratio" of the touch input**. This option is OFF by default, so that the entire touch pad is usable, however that *does* cause the input to be... "stretched", so to speak. For example, if you draw a circle on the touch pad with your finger, you may see the cursor move in an oval. If you want to preserve the aspect ratio, then set this option to ON. That might be preferable for some games, like ones that require you to draw a lot, or simply as a matter of user preference. Note that turning this setting ON *would* necessarily come at the cost of making the usable area of the touch pad a some amount smaller.

- **Added an option to only show the stylus cursor when the touch pad is being touched**. This is different from the "Until Timeout" setting because it will keep the cursor visible even if you keep your finger so still that the cursor does not move at all (With the "Until Timeout" setting, the cursor would disappear even if you are holding the stylus down). Also, with this new setting, the stylus cursor will immediately disappear as soon as you lift your finger instead of lingering for at least one second.

## Windows x64 setup

1. Install [Windows x64 RetroArch Nightly](https://buildbot.libretro.com/nightly/windows/x86_64/RetroArch.7z).
2. If you want to, back up your existing `cores/melondsds_libretro.dll` (rename it melondsds_libretro.dll.old or something).
3. Extract [RGBetroArch](https://github.com/Ham-Berber/RGBetroArch/releases/latest) into the folder containing `retroarch.exe`.
4. Extract [melonds-ds4 ZIP](https://github.com/Ham-Berber/melonds-ds4/releases) into the folder containing `retroarch.exe`.
5. Launch `retroarch-lightbar.exe` first.
6. On an existing setup, check **"Settings --> Drivers --> Controller"** (NOT **"Settings --> Drivers --> Input"**!!) and switch to **sdl3** if necessary, then restart (**"Main Menu --> Restart"**. "Quit" also works).
7. Launch a DS game like you normally would. It should say something like 1.22.2 - melonDS DS (1.4.0-touch.1) in the bottom-left corner.

## Acknowledgments

- [melonDS DS](https://github.com/JesseTG/melonds-ds) by JesseTG and its contributors.
- [melonDS](https://github.com/melonDS-emu/melonDS) by the melonDS team.
- [RetroArch](https://github.com/libretro/RetroArch) by the libretro team and its contributors.
