# Circuit board guide

The board does the same job as the breadboard, with the parts already soldered on by a factory. You load the firmware, plug in the cables, and there are no loose wires.

![The board, front and back](images/board-sides.jpg)

> [!IMPORTANT]
> **Nobody has built this board yet.** It passes all of KiCad's checks, but it hasn't been ordered or tested. Order the smallest number, and test the board before you count on it. You do this at your own risk.

1. [Order the board](#1-order-the-board)
2. [Get the cables](#2-get-the-cables)
3. [Load the firmware](#3-load-the-firmware)
4. [Connect it to Wi-Fi and Apple Home](#4-connect-it-to-wi-fi-and-apple-home)
5. [Fit it in the PC](#5-fit-it-in-the-pc)
6. [Test it](#6-test-it)

Good to know: [the light](#what-the-light-means), [the SETUP button](#the-setup-button), [a restart switch](#add-a-restart-switch), [what happens if something fails](#if-something-fails).

## 1. Order the board

Everything the factory needs is in [`hardware/pcb/production`](../hardware/pcb/production). The part numbers are for JLCPCB, a factory in China that makes boards and solders the parts on. In December 2026 I estimated about US$70 for five boards with two of them assembled, before shipping and tax.

1. Upload `pc-remote-start-gerbers.zip` at [jlcpcb.com](https://jlcpcb.com). Keep 2 layers and 1.6 mm, and pick a colour. The pictures show black.
2. Turn on PCB Assembly for the top side.
3. When it asks for files, upload `pc-remote-start-bom.csv` (the parts) and `pc-remote-start-positions.csv` (where they go).
4. Check that every part was found and is in stock.
5. **Compare the preview with this picture** before you pay. Pin 1 of each chip has to be in the same corner. The names are easy to match, because the preview uses the same ones.

<img src="images/board-assembly.png" alt="Every part with its name, and pin 1 of each chip and connector marked in orange" width="664">

- If a part is turned the wrong way, rotate it in the preview, or ask JLCPCB to correct it in the order notes.
- The ESP32 (U1) may sit about 3 mm too high or too low in the preview. Its two rows of metal pads have to line up with the pads on the board.

## 2. Get the cables

| Part | For example |
|---|---|
| Cable with 4 wires, a JST PH plug on one end and loose crimped sockets on the other | [Pololu 5621](https://www.pololu.com/product/5621), 30 cm |
| The same with 5 wires | [Pololu 5631](https://www.pololu.com/product/5631), 30 cm, also at [Core Electronics](https://core-electronics.com.au/jst-ph-2mm-5pin-female-crimp-cable-30cm-pololu.html) in Australia |
| A 2x5 housing with 2.54 mm spacing, to turn the nine loose sockets into one plug | [Core Electronics](https://core-electronics.com.au/0-1-2-54mm-crimp-connector-housing-2x5-pin-5-pack.html) |
| USB-C cable that carries data, 1 m or longer | |

## 3. Load the firmware

It's the same program as for the breadboard. Set up arduino-cli as in [step 2 of the build guide](build-guide.md#2-load-the-firmware), then plug the board into your computer and run this in the `pc-remote-start` folder:

```bash
arduino-cli compile -u -p /dev/ttyACM0 -b esp32:esp32:esp32c3:CDCOnBoot=cdc,PartitionScheme=min_spiffs firmware/pc-remote-start
```

- `/dev/ttyACM0` is the usual name on Linux. `arduino-cli board list` shows yours.
- If it can't connect, hold SETUP, press RESTART, let go of both, and run it again.

## 4. Connect it to Wi-Fi and Apple Home

A new board opens its own Wi-Fi network, and its light blinks quickly in pairs. You only need a phone:

1. Join the network **PC Remote Start** with the password `homespan`.
2. A page opens by itself. Pick your Wi-Fi and type its password. The board only uses 2.4 GHz.
3. You can also choose your own setup code on that page. The normal one is **466-37-726**.
4. When the light blinks twice every 3 seconds, [add it to Apple Home](build-guide.md#3-add-it-to-apple-home).

## 5. Fit it in the PC

First do the power check in [step 1 of the build guide](build-guide.md#1-check-the-power), with the board in place of the ESP32.

### Get the board and cable ready

Do this at a table:

1. If your PC case has one combined plug for F_PANEL, cut off the pin at the corner marked in the picture below. That plug has a blocked hole there.
2. Push the nine sockets into the 2x5 housing until each one clicks. Follow the F_PANEL part of the picture. It shows the plug as you see it from the wire side.
3. Fill the empty hole with a drop of glue, so the plug only fits one way.

![How the cables connect the board, the PC case and the motherboard](images/board-wiring.png)

| Cable | Wire | Name on the board | F_PANEL pin |
|---|---|---|---|
| 4 wires | black | GND | 8 (GND, beside the gap) |
| | red | BTN | 6 (PWR_BTN) |
| | blue | LED- | 4 (PWR_LED-) |
| | yellow | LED+ | 2 (PWR_LED+) |
| 5 wires | black | GND | 5 (GND) |
| | red | RESET | 7 (RESET) |
| | blue | HDD- | 3 (HDD_LED-) |
| | yellow | HDD+ | 1 (HDD_LED+) |
| | green | NC | 9 (not used by the PC) |

> [!WARNING]
> Other sellers put the wires in a different order. The names on the back of the board tell you which pin is which, so check each wire against them.

### Connect the PC

Are you using the [printed case](case-guide.md)? Then open its steps too, because the cables have to go through its cap first.

1. Shut the PC down, switch off the power supply at the back and unplug it.
2. Press the power button on the case once, then touch bare metal on the case to get rid of static.
3. Unplug the case's plugs from F_PANEL and put them on the board's CASE pins.
4. Plug the two cables into the board and the 2x5 plug onto F_PANEL.
5. Plug in the USB-C cable. Run it out through an empty expansion slot to the port that passed the power check, or to a phone charger.

- **Keep the back of the board off bare metal.** Use plastic spacers and plastic screws (M2), or the [printed case](case-guide.md).
- **Keep the ESP32's antenna end away from metal**, about 15 mm or more, and near a glass panel if you have one. Steel blocks Wi-Fi.

## 6. Test it

Follow [step 5 of the build guide](build-guide.md#5-test-it). Also press the reset button on the case once, and check that the drive light still flickers.

## What the light means

| Light | Meaning |
|---|---|
| Quick pairs of blinks | Its own Wi-Fi network is open. Set it up with your phone. |
| One blink every 3 seconds | It has no Wi-Fi details. |
| On and off, one second each | It's connecting to Wi-Fi. |
| Two blinks every 3 seconds | It's on your Wi-Fi, but not in Apple Home yet. |
| On, with two short gaps every 3 seconds | It's waiting for Apple Home. |
| Always on | Everything works. |

## The SETUP button

**To change the Wi-Fi:** hold SETUP for 3 seconds until the light flickers, then let go. Press it twice, so the light blinks in threes. Hold it for 3 seconds again and let go. The board opens its own network, as in step 4.

**To start from zero:** hold SETUP for 10 seconds. The board forgets the Wi-Fi and Apple Home. Remove the old switch in the Home app before you add it again.

RESTART restarts the ESP32. It doesn't touch the PC.

## Add a restart switch

The board can also press the PC's reset button. Change `RESET_SWITCH` to `true` near the top of the [firmware](../firmware/pc-remote-start/pc-remote-start.ino) and load it again. Apple Home then shows a second switch called "Restart".

It's off at first for a reason: "turn everything on" would turn this switch on too and restart the PC. A reset also skips the normal shutdown, so unsaved work is lost.

## If something fails

The board is designed so that a fault can't do much:

| What fails | What happens |
|---|---|
| The board loses power | The buttons and lights on the case still work. They go straight through the board to the motherboard. |
| The firmware hangs during a press | A small circuit ends the press after about 1 second, and after 2.6 seconds at most. Forcing the power off takes 4. |
| A short circuit on the USB side | A fuse that resets itself limits the current from the USB port. |
| A cable is on the wrong pins | The buttons or lights don't work until you fix it. It shouldn't harm the board or the PC. |
| The PC starts or stops by itself | Unplug the two cables from the board, and put the case's plugs back on F_PANEL. |

The ESP32 and the motherboard never share a wire on the board. Three parts pass the signals across a 4 mm gap as light: one for the power button, one for the reset button and one for the power light. The USB cable and the PC still share a ground if you plug the board into the PC.

## If Wi-Fi is weak

Some steel cases block too much. The ESP32-C3-WROOM-**02U** fits the same pads and has a socket for an antenna on a cable. Swap U1 for it when you order, or have it replaced later.

## Change the board

Open `hardware/pcb/pc-remote-start-pcb.kicad_pro` in KiCad 10. The [schematic (PDF)](../hardware/pcb/pc-remote-start-pcb.pdf) explains why each part is there.

KiCad's board check includes the 4 mm gap, so it warns you if anything crosses it. After a change, export the Gerber files, parts list and positions again. The files in `production` don't update by themselves.
