# KFC225 Autopilot

A DIY desktop flight-simulator autopilot panel inspired by the BendixKing KFC 225 and designed for use with [MobiFlight](https://www.mobiflight.com/).

![KFC225 Autopilot panel](images/kfc225-panel.jpg)

## Repository contents

| Folder | Contents |
|---|---|
| [`pcb`](pcb) | KiCad schematic, PCB design, bill of materials and fabrication files |
| [`hardware`](hardware) | FreeCAD source, 3D-printable parts and laser artwork ([build instructions](hardware/README.md)) |
| [`firmware`](firmware) | MobiFlight firmware source |
| [`firmware/MF_config`](firmware/MF_config) | PA-28 Dakota KFC225 MobiFlight example project |

## Features

- OLED featuring all original segments and annunciators.
- 12 backlit buttons.
- Dual rotary encoder for altitude selection.
- Pitch & Roll axis annunciator.

## Hardware assembly

1. Manufacture the PCB and source the components using the [PCB README](pcb/README.md).
2. Print and prepare the enclosure and controls using the [hardware instructions](hardware/README.md).
3. Assemble the PCB, display, controls and enclosure.

The PCB and hardware READMEs contain the detailed manufacturing, parts, printing and preparation instructions.

## Software setup

1. Download `KFC225.zip` from the [latest GitHub release](../../releases/latest).
2. Extract the archive into:

   ```text
   %LocalAppData%\MobiFlight\MobiFlight Connector\Community
   ```

   The resulting directory should be `Community\KFC225`.
3. Restart MobiFlight and connect the panel over USB.
4. Open **Extras > Settings > MobiFlight Modules**. If necessary, reset the Pico from its board context menu, then select **Update firmware > Community > KFC225 RaspiPico**.
5. Open the supplied PA-28 Dakota example project (`PA28_Dakota_KFC225.mfproj`) from [`firmware/MF_config`](firmware/MF_config) in MobiFlight.

The example project is provided as a starting configuration for the PA-28 Dakota.

## Licence

The firmware is available under the [MIT License](firmware/LICENSE). The PCB, 3D models, fabrication files, artwork and project documentation are available for non-commercial use under [CC BY-NC-SA 4.0](LICENSE.md).

Third-party names and trademarks are not included in these licences. See the [complete licensing details](LICENSE.md).

Big thank you to [Chris Crawford](https://github.com/ccrawford) for his great work on the KAP140 font.