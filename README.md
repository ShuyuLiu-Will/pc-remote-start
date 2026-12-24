# PC Remote Start

Start or shut down your desktop PC from Apple Home, like the remote start on a car.

An ESP32 shows up in Apple Home as a switch called "Desktop". Turning it on or off presses the PC's power button, and the switch always shows whether the PC is really on, even when someone uses the button on the case.

Hardware: Jaycar XC3800 (ESP32-WROOM-32) and an ASUS ROG Crosshair X870E Dark Hero running Ubuntu. Other motherboards with a power button header and a power light header should work too, but their pins are in different places, so check the manual.

**Status, 25 December 2026:** the wiring is in place, and Apple Home shows correctly that the PC is on. The firmware also passes tests against a simulated PC. Turning the real PC off and on from Apple Home hasn't been tested yet.

## Shopping list

| Part | Jaycar number | Buy |
|---|---|---|
| 4N25 optocoupler | ZD1928 | 3, one is a spare |
| 100 ohm resistors, pack of 8 | RR0548 | 1 pack |
| 470 ohm resistors, pack of 8 | RR0564 | 1 pack |
| 220 ohm resistors, pack of 8 | RR0556 | 1 pack, as a backup value |
| 400-point breadboard | PB8820 | 1 |
| Jumper leads, mixed pack | WC6027 | 1 pack, unless you already have 8 pin-to-pin and 4 pin-to-socket leads |

The ESP32 also needs a micro-USB cable that carries data, about 1 m or longer so it reaches a USB port on the back of the PC.

## 1. Check the power

This needs no extra parts. In the BIOS (press Delete at startup, then F7 for Advanced Mode), set:

| Menu | Setting | Value |
|---|---|---|
| Advanced > APM Configuration | ErP Ready | Disabled |
| Advanced > APM Configuration | Max Power Saving | Disabled |
| Advanced > Onboard Devices Configuration | USB power delivery in Soft Off state (S5) | Enabled |

The manual doesn't explain Max Power Saving, so off is the safe choice. Save with F10.

Plug the ESP32 into a USB port on the back of the PC, shut the PC down, and look at two lights:

1. **The light on the ESP32 should stay on.** If it goes out, try another port. If no port works, use a phone charger instead.
2. **The power light on the case should go out.** The ESP32 reads this signal to know whether the PC is on. If the light stays on, leave the case's light plugged in where it is, and in step 4 connect LED+ and LED- to the +5V and Ground pins of an ADD GEN2 header instead. The manual says lights on that header only work while the PC is on. Never connect its Data pin.

## 2. Load the firmware

Install [arduino-cli](https://arduino.github.io/arduino-cli/), then the ESP32 boards and the HomeSpan library. This was built with ESP32 3.3.12 and HomeSpan 2.1.8.

```bash
arduino-cli core install esp32:esp32 --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli lib install HomeSpan
```

Plug the ESP32 into the computer and run:

```bash
git clone https://github.com/ShuyuLiu-Will/pc-remote-start.git
cd pc-remote-start
arduino-cli compile -u -p /dev/ttyUSB0
```

If the ESP32 is on a different port, `arduino-cli board list` shows which one.

If it gets stuck on "Connecting...", hold the Boot button on the ESP32 until it carries on.

Then open the ESP32's console:

```bash
arduino-cli monitor -p /dev/ttyUSB0 -c 115200
```

Type `W`, press Enter, then give it the Wi-Fi name and password. The ESP32 only uses 2.4 GHz. The password is saved on the ESP32 and not in this folder. Ctrl+C closes the console.

## 3. Add it to Apple Home

1. In the Home app, open More (...) > Home Settings > Home Hubs & Bridges and check that the Apple TV is listed. The switch needs a home hub, and so does controlling it away from home.
2. Tap + > Add Accessory > More Options and choose Desktop.
3. Tap Add Anyway when it says the accessory is not certified, then enter HomeSpan's default code, **466-37-726**.

This works before any wiring. Until the wires are in place, the switch goes back to off 10 seconds after it is turned on.

## 4. Put it together

Build the breadboard first, away from the PC and with the USB cable unplugged.

![Breadboard layout](breadboard.svg)

| Part | Where it goes |
|---|---|
| ESP32 | Rows a and h, columns 1 to 19, with the USB plug pointing off the end. The 5V pin goes in h1. |
| Optocoupler 1, the finger | Columns 22 to 24, across the middle gap, with its dot at f24 |
| Optocoupler 2, the eye | Columns 26 to 28, across the middle gap, with its dot at e26 |
| 100 ohm resistor | i20 to i24 |
| 470 ohm resistor | c26 to c30 |
| Pin-to-pin leads | j10 to j20, j6 to j23, g23 to g28, j9 to j27 |

The optocoupler legs arrive spread apart. Bend them gently until they stand straight, then push them in.

Open this page on your phone first, because the PC will be off. These pins switch the PC on and off, so check every wire before you power it up. You do this at your own risk.

Then shut the PC down, switch off the power supply at the back and unplug it. Press the power button on the case once to use up any power that is left, and touch bare metal on the case to get rid of static. Unplug the case's power button and power light from F_PANEL, and connect both sides to the breadboard:

| F_PANEL pin on the motherboard | Pin-to-socket lead | Pin-to-pin lead to the case's plug |
|---|---|---|
| PWR_LED+ | a30 | b30 to the light's + |
| PWR_LED- | a27 | b27 to the light's - |
| PWR_BTN beside LED- | a23 | b23 to the button |
| PWR_BTN beside the gap | a22 | b22 to the button's other side |

![Which F_PANEL pins to use](f_panel.svg)

- F_PANEL is on the bottom edge of the motherboard, between the wide USB header and the coin battery. Pages 18 and 30 of the [motherboard's manual](https://dlcdnets.asus.com/pub/ASUS/mb/SocketAM5/ROG_CROSSHAIR_X870E_DARK_HERO/E27914_ROG_CROSSHAIR_X870E_DARK_HERO_EM_V2_WEB.pdf) show it. All four pins are on the row that has the gap, which is the row further from the edge of the board.
- The button works either way round. The light does not, and it may look a little dimmer than before.
- If the case has one combined plug for F_PANEL, use 4 more pin-to-socket leads to carry the reset button and drive light from the motherboard to that plug.
- The USB cable leaves the case through an empty expansion slot and plugs into a USB port on the back.
- Stick the breadboard down so nothing on it touches bare metal, with the ESP32's antenna end near the glass.

This is the same circuit as a diagram:

![Wiring diagram](wiring.svg)

The KiCad schematic, with the reason for each part written next to it, is `kicad/pc-remote-start.kicad_sch`. `kicad/pc-remote-start.pdf` is the same sheet for viewing without KiCad.

## 5. Test it

1. With the PC on, the switch should show on.
2. Turn the switch off. Ubuntu shows its power-off window and shuts down after 60 seconds.
3. Turn the switch on. The PC should start.
4. Press the button on the case. The switch should follow.
5. Start the PC again and turn the switch off at the login screen, before logging in. This case has not been checked.

## How it behaves

| Action | Result |
|---|---|
| Turn on | One short press. If the PC has not started after 10 seconds, the switch goes back to off. |
| Turn off | One short press. Ubuntu shuts down after 60 seconds, unless someone clicks Cancel. If the PC is still on after 3 minutes, the switch goes back to on. |
| Turn off while the PC is asleep | The press wakes the PC up. |
| Shut down or start the PC any other way | The switch follows within a few seconds. |

Each press lasts 0.3 seconds, far short of the 4 seconds that force the power off. A frozen PC still needs someone to hold the button on the case.

## If something is wrong

| Problem | Try this |
|---|---|
| The PC does not react | Swap the leads in a22 and a23. This does no harm. |
| The switch always shows off | If the case's power light is dark too, LED+ and LED- are swapped or on the wrong pins. If the case's light is on, check that optocoupler 2 has its dot at e26. If both are right, change the 470 ohm resistor to 220 ohm. |
| The switch always shows on | The power light stays lit while the PC is off. See step 1. |
| The switch goes back to on after 3 minutes | Ubuntu ignored the button. The screen was locked, or someone clicked Cancel. |
| Home says No Response | The ESP32 has lost power or Wi-Fi. Check its light first. |
| The wires keep coming loose | Breadboards are only meant for testing. Tape the four motherboard leads into one block, or put them on the Q-connector from the motherboard's box, and tape the cables flat to the breadboard. For a lasting version, solder the same layout onto a board with breadboard-style holes, such as Jaycar HP9572. |
