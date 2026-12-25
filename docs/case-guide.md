# Case guide

Pebble is a small 3D-printed case for the [circuit board](board-guide.md). It's 54 x 70 x 24 mm, and four magnets hold it to the steel inside the PC. It doesn't fit the breadboard version.

![A small white case with a dark grey cap](images/case.jpg)

> [!IMPORTANT]
> **Nobody has printed this case yet.** It has only been checked on the computer. Print one, try the fit, and have someone qualified check the design before you leave it in your PC. You do this at your own risk.

1. [Get the parts](#1-get-the-parts)
2. [Print it](#2-print-it)
3. [Put it together](#3-put-it-together)

If something doesn't fit or work, see [Good to know](#good-to-know).

## 1. Get the parts

| Part | How many |
|---|---|
| The [circuit board](board-guide.md) and its cables | 1 |
| Disc magnets, 10 x 2 mm, N42 or stronger | 4 |
| Socket head screws, M2 x 8 mm | 2 |
| PETG or ASA filament | about 45 g |

> [!WARNING]
> Small magnets are dangerous if swallowed. Keep them away from children, also while you build this.

## 2. Print it

The files are in [`hardware/case`](../hardware/case). Click an STL file on GitHub to turn it around in 3D.

| File | How many | Colour | Time |
|---|---|---|---|
| `shell.stl` | 1 | white or another light colour | 2 h 35 min |
| `cap.stl` | 1 | dark grey in the pictures | 23 min |
| `strip.stl` | 2 | any | 7 min each |

- **Use PETG or ASA.** PLA can go soft in a warm PC.
- **Settings:** 0.4 mm nozzle, 0.2 mm layers, 3 walls, 15 % infill, no supports.
- **The files already lie the right way up.** The shell stands tall, so give it a 5 mm brim.
- **The light:** the board's status light shines through a thin spot in the top of the shell. A dark shell blocks it, so drill that spot open with a 2 mm bit. It is 3.9 mm from the small hole, towards the cap.
- **If the cap is too tight,** sand its inner rim a little.

The times are PrusaSlicer's estimates. To change the case, open the STEP files in a CAD program such as Fusion 360 or FreeCAD.

## 3. Put it together

![The board slides into the shell, two strips with magnets go into the bottom, and the cap closes it with two screws](images/case-open.jpg)

First follow the [board guide](board-guide.md) up to [Connect the PC](board-guide.md#connect-the-pc). By then the firmware is on the board and the cables are ready.

1. Shut the PC down, switch off the power supply at the back and unplug it.
2. Press two magnets into each strip. If they are loose, a piece of tape holds them.
3. Slide the strips into the two channels in the bottom of the shell. The cap is meant to keep them in, so they need no glue.
4. Pass the two cables and the PC case's plugs through the long window in the cap. Then plug them into the board as in [Connect the PC](board-guide.md#connect-the-pc).
5. Fold the cables back under the board and slide the board into the shell, USB end last.
6. Push the cap on and put in the two screws. They cut their own thread, so turn them slowly and stop when they touch.
7. Put the case on the floor of the PC, away from fans, and plug in USB-C. Where the USB cable leaves the PC, cover sharp metal edges with fabric tape so they don't rub it.

| The cables leave through the cap | In the PC |
|---|---|
| ![The cap with the USB-C plug above and the coloured wires coming out of the window below](images/case-cables.jpg) | ![The case on the floor of a PC, below the motherboard](images/case-in-pc.jpg) |

## Good to know

- **Plugs:** the window takes plugs up to 5.9 mm thick. If your PC case has one combined plug, it can be up to 15 mm long.
- **SETUP button:** press it through the small hole with a wooden toothpick, not with anything metal.
- **RESTART button:** it's hidden inside. Unplug USB-C for a few seconds instead.
- **Magnets:** they only hold on steel. On an aluminium PC case, use strong double-sided tape. The plastic under them is only about 1 mm thick, so replace the shell if it ever cracks.
- **Moving the PC:** take the case out first, or tape it down.
- **Wi-Fi:** try it in the closed PC before you tidy the cables. Steel blocks part of the signal.
