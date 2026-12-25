<p align="center">
  <img src="docs/images/banner.png" alt="PC Remote Start" width="100%">
</p>

<p align="center">
  <b>Start or shut down your desktop PC from Apple Home, like the remote start on a car.</b>
</p>

<p align="center">
  <a href="docs/build-guide.md">Build guide</a> &nbsp;•&nbsp;
  <a href="#what-you-need">Parts</a> &nbsp;•&nbsp;
  <a href="#the-circuit-board">Circuit board</a> &nbsp;•&nbsp;
  <a href="#the-case">Case</a> &nbsp;•&nbsp;
  <a href="#the-circuit">Schematic</a> &nbsp;•&nbsp;
  <a href="firmware/pc-remote-start/pc-remote-start.ino">Firmware</a> &nbsp;•&nbsp;
  <a href="docs/build-guide.md#if-something-is-wrong">Troubleshooting</a>
</p>

![A tap in Apple Home reaches the ESP32 over Wi-Fi. The finger presses the PC's power button, and the eye watches the power light and reports the real state back.](docs/images/overview.png)

A small ESP32 board sits inside the PC and shows up in Apple Home as a switch called "Desktop". Tap the switch and it presses the power button for you. It also watches the power light, so the switch shows whether the PC is really on, even when someone uses the button on the case.

- **Works away from home** through an Apple TV or HomePod, with no extra app or account.
- **The button on the case still works** as before.
- **The pins never touch.** The finger and the eye are optocouplers, small chips that pass a signal across as light. The ESP32's pins never connect to the motherboard's pins. Only the USB cable joins the two grounds.
- **No soldering.** Everything plugs into a breadboard.

> [!NOTE]
> **Status, 25 December 2026:** it works. I turned my PC off and on from Apple Home, and I also started it over mobile data, without the home Wi-Fi. Two things haven't been tested yet: turning the PC off at the login screen, and turning it off while it's asleep.

## What you need

- **A desktop PC** with pins for the power button and the power light on its motherboard. It has to shut down when you press the power button. I use an ASUS ROG Crosshair X870E Dark Hero with Ubuntu, and nothing else has been tried yet.
- **Power while the PC is off.** This can be a USB port that stays on after shutdown, which is often a BIOS setting, or a phone charger.
- **An iPhone, iPad or Mac** with the Home app, and 2.4 GHz Wi-Fi.
- **An Apple TV or HomePod** as a home hub, to use the switch away from home.
- **These parts.** At Jaycar in December 2026, the ESP32 cost A$52, the jumper leads about A$19, and everything else about A$18 together.

| Part | How many | Jaycar number |
|---|---|---|
| ESP32 board with 38 pins | 1 | XC3800 |
| Micro-USB cable that carries data, 1 m or longer | 1 | |
| 4N25 optocoupler | 2, and a spare | ZD1928 |
| 100 ohm resistor | 1 | RR0548 |
| 470 ohm resistor | 1 | RR0564 |
| 220 ohm resistor, as a backup value | 1 | RR0556 |
| 400-point breadboard | 1 | PB8820 |
| Jumper leads | 8 pin-to-pin, and 4 pin-to-socket (8 if your case has one combined plug) | WC6027 |

## Build it

The **[build guide](docs/build-guide.md)** shows every step with pictures.

1. **Check the power.** The ESP32 has to stay on while the PC is off.
2. **Load the firmware** and connect the ESP32 to your Wi-Fi.
3. **Add it to Apple Home.**
4. **Put it together.** Plug the parts into the breadboard, then connect it between the motherboard and the case.
5. **Test it.**

<p align="center">
  <a href="docs/build-guide.md"><img src="docs/images/breadboard.png" alt="Breadboard layout, with the hole for every part and lead" width="500"></a>
</p>

Blue is the power button and orange is the power light in the breadboard pictures.

## The circuit board

The breadboard is for trying it out. This board does the same job without loose wires, and it's only 47 x 40 mm.

<p align="center">
  <a href="docs/board-guide.md"><img src="docs/images/board.jpg" alt="A small black circuit board with a USB-C socket, an ESP32, and plugs for the PC case and the motherboard" width="720"></a>
</p>

- **USB-C** for power.
- **Plugs instead of loose wires.** The case's plugs go straight onto the board, and two cables go to the motherboard.
- **The reset button and drive light too.** Everything on the case keeps working, even when the board has no power.
- **Wi-Fi setup from a phone.** You only need a computer once, to load the firmware.
- **Two halves that never touch.** Only light crosses the 4 mm gap in the middle.

The **[circuit board guide](docs/board-guide.md)** shows how to order it with the parts soldered on, and how to fit it. The picture is made from the design files. The board passes all of KiCad's checks, but **nobody has built one yet**.

## The case

Pebble is a 3D-printed case for the circuit board. It keeps the board off bare metal, and magnets hold it to the steel inside the PC.

<p align="center">
  <a href="docs/case-guide.md"><img src="docs/images/case.jpg" alt="A small white case with rounded edges and a dark grey cap" width="720"></a>
</p>

- **Small.** It's 54 x 70 x 24 mm.
- **No glue and no supports.** It's three parts to print, with four magnets and two screws.
- **Room for the plugs.** All cables leave through the cap.

The **[case guide](docs/case-guide.md)** has the files to print, the settings and every step. The picture is made from the design files. The case has only been checked on the computer, and **nobody has printed one yet**.

## How it behaves

Turning the PC off and on is tested on the real PC. The row about sleep isn't tested yet.

| Action | Result |
|---|---|
| Turn on | One short press. If the PC hasn't started after 10 seconds, the switch goes back to off. |
| Turn off | One short press. Ubuntu shuts down after 60 seconds, unless someone clicks Cancel. If the PC is still on after 3 minutes, the switch goes back to on. |
| Turn off while the PC is asleep | The press wakes the PC up, and the switch goes back to on after 3 minutes. |
| Start or shut down the PC any other way | The switch follows within a few seconds. |

Two things it can't do:

- **Shut down a locked PC.** Ubuntu ignores the power button while the screen is locked.
- **Turn off a frozen PC.** Each press lasts 0.3 seconds, far short of the 4 seconds that force the power off. Someone has to hold the button on the case.

## The circuit

[![The ESP32 presses the power button through one optocoupler and reads the power light through another](docs/images/circuit.png)](hardware/pc-remote-start.pdf)

The [full schematic (PDF)](hardware/pc-remote-start.pdf) explains why each part is there. To change the circuit, open `hardware/pc-remote-start.kicad_pro` in KiCad 10.

## What's in here

| Folder | What's inside |
|---|---|
| [`firmware/pc-remote-start`](firmware/pc-remote-start) | The ESP32's program, made with [HomeSpan](https://github.com/HomeSpan/HomeSpan) |
| [`hardware`](hardware) | The breadboard circuit as a KiCad schematic and a PDF |
| [`hardware/pcb`](hardware/pcb) | The circuit board: KiCad files, a 3D model, and the files for the factory |
| [`hardware/case`](hardware/case) | The case: STL files to print and STEP files to edit |
| [`docs`](docs) | The guides and their pictures. The drawings are SVG files you can edit. |

## Licence

[MIT](LICENSE). You can use, change and share this project, as long as you keep the copyright notice and the licence text with it.

One exception: the footprints in [`hardware/pcb/pc-remote-start.pretty`](hardware/pcb/pc-remote-start.pretty) and the TLP172AM symbol come from KiCad's libraries. They keep [KiCad's licence](hardware/pcb/pc-remote-start.pretty/LICENSE.md), which lets you use them in your own boards.

<sub>This project isn't connected with Apple, ASUS or Jaycar.</sub>
