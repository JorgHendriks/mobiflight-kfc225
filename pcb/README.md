# PCB

![KFC225 PCB rendering](images/kfc225-pcb-render.png)

## PCB manufacturing

The fabrication files for the PCB are included in:

[Download the KFC225 v1.0 PCB fabrication files](kfc225_fab_v1.0.zip)

Upload the ZIP archive directly to your PCB manufacturer.

## Schematic

[View the full-resolution schematic](KFC225_schematic.pdf)

## Bill of materials

| Designators | Quantity | Component | Specification |
|---|---:|---|---|
| SW1–SW4, SW7–SW14 | 12 | Illuminated tactile switch | 6 × 6 × 7.2 mm, six pins |
| R1–R15 | 15 | Resistor | 220 ohm, 1206 package |
| R21 | 1 | Resistor | 4.7 kohm, 1206 package |
| R22 | 1 | Resistor | 10 kohm, 1206 package |
| Q1 | 1 | NPN transistor | BC847, SOT-23 package |
| Q2 | 1 | P-channel MOSFET | AO3401A, SOT-23 package |
| D1–D2 | 3 | LED | 3 mm, through-hole, red |
| D3 | 3 | LED | 3 mm, through-hole, white |
| RE_ALT_SEL1 | 1 | Rotary encoder | PEC11D-4120F-S0015 |
| J1 | 1 | Socket header | 2 × 8 pins, 2.54 mm pitch |
| - | 2 | Socket header | 20 pins, 2.54 mm pitch |
| - | 2 | Male pin header | 20 pins, 2.54 mm pitch |
| A1 | 1 | Microcontroller board | Raspberry Pi Pico |
| - | 1 | OLED display | 256 × 64 pixels, SSD1322 controller, 16-pin interface |

4.7kohm can be replaced with 10kohm to reduce BOM.

## Parts

### Illuminated tactile switches

The PCB uses twelve illuminated (white) tactile switches:

- Body size: 6 × 6 mm
- Total height: 7.2 mm
- Six pins

![Illuminated tactile switch dimensions and pin layout](https://raw.githubusercontent.com/JorgHendriks/mobiflight-gtx335-transponder/main/pcb/images/illuminated-tactile-switch-dimensions.jpg)

Check the dimensions and six-pin layout against the PCB footprint before ordering. Similar-looking switches may have a different height, LED polarity or pin arrangement.

### OLED display

Use a [256 × 64 graphic OLED module with an SSD1322 controller](https://nl.aliexpress.com/item/1005003091450549.html) and a 16-pin interface.


![SSD1322 OLED module dimensions and connector](https://raw.githubusercontent.com/JorgHendriks/mobiflight-gtx335-transponder/main/pcb/images/ssd1322-oled-dimensions.jpg)

Check that the module has the correct controller, resolution and interface. Some modules are sold without the interface board or with a different chipset.

### Raspberry Pi Pico

The PCB is designed for a Raspberry Pi Pico. Install it in the corresponding footprint, observing the orientation shown in the PCB layout.

## Assembly notes

### Configure the OLED for 4-wire SPI

Before installing the OLED module, configure it for the **4-wire SPI interface**. This is selected using the small 0-ohm jumper resistors on the OLED module.

![SSD1322 OLED 4-wire SPI resistor jumper locations](https://raw.githubusercontent.com/JorgHendriks/mobiflight-gtx335-transponder/main/pcb/images/ssd1322-4spi-configuration.jpg)

The highlighted area shows the resistor positions used to select the interface mode. Set the jumpers for 4-wire SPI as indicated on the display module.

### Final checks

- Each tactile switch contains a polarity-sensitive LED.
- The **small square PCB pad is ground** and must connect to the negative LED terminal (short).
- To test the switch LEDs during assembly, apply 3–5 V DC to pin 2 of the EXT LED connector and connect the supply ground to any PCB ground point.
