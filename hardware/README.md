# Enclosure and controls

## Hardware

Required screws:

- 4 × M2.5 × 4 mm
- 4 × M2 × 8 mm

Matte black paint is required for the relevant enclosure parts.

## 3D printing

Use the supplied **3MF files** for the intended print settings.

| Part | Filament | Nozzle | Wall Generator | Ironing |
| :--- | :--- | :--- | :--- | :--- |
| **Body** | Matte black | 0.4 mm | Classic | Off |
| **Encoder (Outer)** | Matte black | 0.4 mm | Arachne | Top surfaces (23%) |
| **Encoder (Inner)** | Matte black | 0.4 mm | Arachne | Off |
| **Faceplate** | White | 0.4 mm | Arachne | Off |
| **Buttons** | White | **0.2 mm** | Classic | Topmost (10%) |

### Print Notes
* **Top-down parts:** Print the **Faceplate** and **Encoder (Inner)** face-down on a **smooth PEI build plate** (or equivalent) with **106% initial layer flow**.
* **Buttons:** Choose either the **multicolour** or **debossed** version. If using the debossed version, fill the lettering with black pastel.

## Painting

> **! Important:** Mask the areas where LED light needs to pass through before painting the faceplate matte black.

## Laser engraving

Use the supplied [laser artwork](laser.svg) for the faceplate. The following procedure and settings are for a **Mecpow X3 Pro (10 W diode laser)**.

1. Place the faceplate in the laser work area on top of a piece of cardboard and focus the laser on its top surface.
2. Remove the faceplate.
3. Engrave the alignment outline onto the cardboard at **50% power, 2000 mm/min**.
4. Place the faceplate back inside the engraved outline.
5. Engrave the faceplate artwork:
   - Raster: **15% power, 2600 mm/min**
   - Engrave: **15% power, 2600 mm/min**

These are reference settings; results may vary depending on the material and machine. Test the settings on a spare or inconspicuous piece before engraving the finished faceplate.

## OLED filter

Print the [OLED filter artwork](lcd_colour_filter_cutout.svg) onto **red/orange 0.3 mm foil** using a laser printer, then cut it to size.

## Light Sensor

From the inside of the faceplate, apply a small dot of hot glue into the right-side hole to mimic the translucent light sensor.

## Source files

- [FreeCAD enclosure source](KFC225.FCStd)
- [FreeCAD dual encoder source](KFC225_dual_encoder.FCStd)
- [Laser artwork](laser.svg)
- [OLED filter cutout artwork](lcd_colour_filter_cutout.svg)
