# SC Overlay

Control your Windows desktop in VR with your eyes. SC Overlay is a SteamVR overlay: look at something and click.

![The desktop in VR with its keyboard](docs/overlay-keyboard.png)

## Who it's for

Meta Quest Pro streaming over Steam Link or Virtual Desktop, with Quest Pro or Valve Index controllers or tracked hands.

## Install

Download [SCOverlay-win-Setup.exe](../../releases/latest/download/SCOverlay-win-Setup.exe) and run it. One click, nothing to set up. It starts with SteamVR from then on and updates itself: a new version downloads in the background, and **Install now** in the settings puts it in within seconds without leaving VR (or it goes in at the next start).

Windows may say the publisher is unknown: click **More info**, then **Run anyway**.

Uninstalling (Windows Settings › Apps) puts your Steam Link settings back the way they were, so face tracking keeps working.

## Requirement

Eye tracking that reaches the PC. On Steam Link that is the face tracking you already use with VRCFaceTracking; SC Overlay reads the eye data alongside it, and nothing in your setup changes. On Virtual Desktop, turn on forwarding face and eye tracking to the PC in its settings.

## Controls

| | Quest Pro | Index | Hands |
|---|---|---|---|
| Click | trigger | trigger | pinch |
| Right click | stick press | stick press | thumb to middle finger (Steam Link) |
| Scroll | stick | stick | pinch and swipe up or down |
| Show or hide the desktop | both triggers and both grips together | left trackpad click | look at your open palm |
| Move the desktop | hold the grip while looking at it | hold the grip while looking at it | |
| Point with the controller instead of your eyes | both triggers together | both triggers together | |

To drag anything (move a window, select text, whatever), hold the trigger and move your head.

While you hold the desktop with the grip, push the stick up or down to resize it. Look at the keyboard while you do it and the stick resizes the keyboard instead.

Every combo can be changed in the settings (the gear under the desktop): one button or a combination, set separately for Quest and Index controllers.

![The settings in VR](docs/settings.png)

The padlock next to the gear locks the desktop in place, so a grip can't move it. Press it again to unlock.

## Eye calibration

The first time, calibration starts by itself: look at the centre, keep your head still, then follow the dots with your eyes only. Repeat it any time with **Calibrate eyes** in the settings; every run makes it steadier.

## Problems

Open an [issue](../../issues) on GitHub and attach `scoverlay.log` and `scoverlay.prev.log` from `%APPDATA%\SCOverlay`.

No eye data? On the Quest Pro, turn on eye tracking (Settings › Movement tracking) and allow it for Steam Link or Virtual Desktop (Settings › Apps › Permissions). On Virtual Desktop, also turn on forwarding face and eye tracking to the PC.

## Privacy

Your eye data goes nowhere: it stays on your PC.

When SC Overlay crashes it sends only the error message, its version and the Windows version, nothing from your PC; you can switch this off in the settings.

## Building

`build.bat` with Visual Studio 2022 Build Tools (C++) builds `bin\scoverlay.exe`. `scoverlay.exe --preview` draws every panel into `%APPDATA%\SCOverlay\preview` without SteamVR.

## License

MIT, see [LICENSE](LICENSE). OpenVR and picojson are under their own BSD licences, Velopack under MIT.
