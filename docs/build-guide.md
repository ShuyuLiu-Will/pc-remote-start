# Build guide

Open this page on your phone before you start, because the PC will be off for part of it.

You need everything in the [parts list](../README.md#what-you-need). The motherboard in this guide is an ASUS ROG Crosshair X870E Dark Hero. Other motherboards have the same pins in a different place, so look for "front panel" or "F_PANEL" in the manual.

> [!WARNING]
> These pins switch the PC on and off. Check every wire before you power it up. You do this at your own risk.

1. [Check the power](#1-check-the-power)
2. [Load the firmware](#2-load-the-firmware)
3. [Add it to Apple Home](#3-add-it-to-apple-home)
4. [Put it together](#4-put-it-together)
5. [Test it](#5-test-it)

If you get stuck, see [If something is wrong](#if-something-is-wrong).

## 1. Check the power

The ESP32 has to stay on while the PC is off, or it can't hear Apple Home. For this step you only need the ESP32 and its USB cable.

In the BIOS (press Delete at startup, then F7 for Advanced Mode), set:

| Menu | Setting | Value |
|---|---|---|
| Advanced > APM Configuration | ErP Ready | Disabled |
| Advanced > APM Configuration | Max Power Saving | Disabled |
| Advanced > Onboard Devices Configuration | USB power delivery in Soft Off state (S5) | Enabled |

The manual doesn't explain Max Power Saving, so off is the safe choice. Save with F10.

Plug the ESP32 into a USB port on the back of the PC, shut the PC down, and look at two lights:

1. **The light on the ESP32 should stay on.** If it goes out, try another port. If no port works, use a phone charger instead.
2. **The power light on the case should go out.** The ESP32 reads this light to know whether the PC is on. If it stays on, read [If the case light never goes out](#if-the-case-light-never-goes-out) before step 4.

## 2. Load the firmware

You can do this step in your browser, on the [install page](https://shuyuliu-will.github.io/pc-remote-start/#install). Then carry on with [step 3](#3-add-it-to-apple-home).

To use arduino-cli instead, take any computer that is on. Install [arduino-cli](https://arduino.github.io/arduino-cli/), open a terminal, then add the ESP32 boards and the HomeSpan library:

```bash
arduino-cli core install esp32:esp32 --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli lib install HomeSpan
```

This was built with ESP32 3.3.12 and HomeSpan 2.1.8.

Plug the ESP32 into that computer and run:

```bash
git clone https://github.com/ShuyuLiu-Will/pc-remote-start.git
cd pc-remote-start
arduino-cli compile -u -p /dev/ttyUSB0 firmware/pc-remote-start
```

- `/dev/ttyUSB0` is the usual name on Linux. On a Mac or on Windows it's different, and `arduino-cli board list` shows it.
- If Linux says "permission denied", run `sudo usermod -aG dialout $USER`, then log out and back in.
- If it gets stuck on "Connecting...", hold the BOOT button on the ESP32 until it carries on.

Then open the ESP32's console:

```bash
arduino-cli monitor -p /dev/ttyUSB0 -c 115200
```

Type `W`, press Enter, then give it the Wi-Fi name and password. The ESP32 only uses 2.4 GHz. The password is saved on the ESP32 and not in this folder. Ctrl+C closes the console.

## 3. Add it to Apple Home

1. In the Home app, tap + > Add Accessory > More Options and choose Desktop.
2. Tap Add Anyway when it says the accessory is not certified.
3. Enter HomeSpan's default code, **466-37-726**.

To use the switch away from home you also need a home hub, such as an Apple TV or a HomePod. To check that you have one, open More (...) > Home Settings > Home Hubs & Bridges.

This works before any wiring. Until the wires are in place, the switch goes back to off 10 seconds after it is turned on.

## 4. Put it together

### Build the breadboard

Do this away from the PC, with the USB cable unplugged. On a breadboard, the letters are rows and the numbers are columns. Hold it with column 1 at the top, as in the picture.

<img src="images/breadboard.png" alt="Breadboard layout, with the hole for every part and lead" width="664">

| Part | Where it goes |
|---|---|
| ESP32 | Rows a and h, columns 1 to 19, with the USB plug at column 1. The 5V pin goes in h1. |
| Optocoupler 1, the finger | Columns 22 to 24, across the middle gap, with its dot at f24 |
| Optocoupler 2, the eye | Columns 26 to 28, across the middle gap, with its dot at e26 |
| 100 ohm resistor | i20 to i24 |
| 470 ohm resistor | c26 to c30 |
| 4 pin-to-pin leads | j10 to j20, j6 to j23, j9 to j27, g23 to g28 |

- The legs of a new optocoupler are spread apart. Bend them gently until they stand straight, then push them in.
- An optocoupler only works one way round, so check where its dot is. A resistor works either way round.
- If you have a multimeter, check a22, a23, a27 and a30 against each other. No two of them should beep.

### Connect the PC

Did the case light stay on in step 1? Then read [If the case light never goes out](#if-the-case-light-never-goes-out) first.

1. Shut the PC down, switch off the power supply at the back and unplug it.
2. Press the power button on the case once, to use up any power that is left.
3. Touch bare metal on the case to get rid of static.
4. Unplug the case's power button and power light from F_PANEL.
5. Connect the motherboard to row a with pin-to-socket leads, and the case's plugs to row b with pin-to-pin leads:

| Motherboard pin | Row a | Case plug | Row b |
|---|---|---|---|
| PWR_LED+ | a30 | power light + | b30 |
| PWR_LED- | a27 | power light - | b27 |
| PWR_BTN beside PWR_LED- | a23 | power button | b23 |
| PWR_BTN beside the gap | a22 | power button, other hole | b22 |

<img src="images/front-panel.png" alt="Where F_PANEL is on the motherboard, and which breadboard hole each pin goes to" width="664">

- Pages 18 and 30 of the [motherboard's manual](https://dlcdnets.asus.com/pub/ASUS/mb/SocketAM5/ROG_CROSSHAIR_X870E_DARK_HERO/E27914_ROG_CROSSHAIR_X870E_DARK_HERO_EM_V2_WEB.pdf) show the same pins. Match them by name, not by position.
- All four pins are in the row that has the gap. That row is further from the edge of the motherboard.
- The case's button works either way round. The light doesn't. Its + is usually marked on the plug, or it's the coloured wire and not the black or white one.
- If the case has one combined plug for F_PANEL, use 4 more pin-to-socket leads to carry the reset button and drive light from the motherboard to that plug.
- Run the USB cable out through an empty expansion slot, then into the port that passed step 1 or to your phone charger.
- Stick the breadboard down so that nothing on it touches bare metal, with the ESP32's antenna end near the glass side panel. Metal blocks Wi-Fi.

Then plug the PC in, switch on the power supply and press the button on the case. The case light may look a little dimmer than before.

### If the case light never goes out

If the light stayed on in step 1, the ESP32 would think the PC is always on. Read a light that does go out instead. Page 29 of the motherboard's manual says that lights on its ADD GEN2 headers only work while the PC is on. Nobody has tried this with this project yet.

- Leave the case's power light plugged into the motherboard, and leave b27 and b30 empty.
- Connect a30 to the +5V pin and a27 to the Ground pin of an ADD GEN2 header, not to PWR_LED+ and PWR_LED-.
- Never connect anything to that header's Data pin.

## 5. Test it

1. With the PC on, the switch should show on.
2. Turn the switch off. Ubuntu shows its power-off window and shuts down after 60 seconds.
3. Turn the switch on. The PC should start. Switch off Wi-Fi on your phone first if you also want to test it as if you were away from home.
4. Press the button on the case. The switch should follow.
5. Start the PC again and turn the switch off at the login screen, before anyone logs in. This hasn't been tried yet.

[How it behaves](../README.md#how-it-behaves) lists everything the switch should do, and the two things it can't.

## If something is wrong

Before you move any wire, shut the PC down, switch off the power supply and unplug it.

| Problem | Try this |
|---|---|
| The PC doesn't react | Swap the leads in a22 and a23. This does no harm. |
| The switch always shows off | Look at the case light while the PC is on. If it's dark, LED+ and LED- are swapped or on the wrong pins. If it's lit, check that optocoupler 2 has its dot at e26. If that's right too, change the 470 ohm resistor to 220 ohm (red, red, black, black, brown). |
| The switch always shows on | The case light stays lit while the PC is off. See [If the case light never goes out](#if-the-case-light-never-goes-out). |
| The switch goes back to on after 3 minutes | If the screen was locked or someone clicked Cancel, Ubuntu ignored the button. If not, the press probably didn't reach the PC. Press the button on the case once, briefly. If nothing happens, a lead in row 22 or 23 is loose. If the power-off window appears, click Cancel, then check the lead from j10 to j20, the 100 ohm resistor and optocoupler 1. |
| Home says No Response | The ESP32 has lost power or Wi-Fi. Check its light first. |
| The wires keep coming loose | See [Make it last](#make-it-last). |

## Make it last

Breadboards are only meant for testing, and a pulled wire can come out.

- **For now:** tape the four motherboard leads into one block, or put them on the Q-connector from the motherboard's box. Tape the cables flat to the breadboard.
- **For good:** solder the same layout onto a board with breadboard-style holes, such as Jaycar HP9572.
