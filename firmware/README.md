# KFC225

This project is based on the [MobiFlight Community Template](https://github.com/MobiFlight/CommunityTemplate).

## Architecture

The architecture intentionally keeps the device as a **passive LCD**. MobiFlight sends message IDs, each addressing a specific segment of the screen or panel. All autopilot and display logic runs on the PC in the `.mfproj` configuration.

The PA-28 KFC225 implementation is based on Asobo's KAP140 implementation, which has some quirks. The example configuration addresses some of these behaviours, most notably ensuring the correct ARMED state is displayed.

## Compile

1. Install [Visual Studio Code](https://code.visualstudio.com/) and the **PlatformIO IDE** extension.
2. Open the repository's `firmware` folder in VS Code.
3. Allow PlatformIO to initialize and install the project dependencies.
4. Select the `kfc225_raspberrypico` environment.
5. Run **PlatformIO: Build** from the PlatformIO toolbar or Command Palette.