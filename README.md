# Locker Shake Sensor

A small battery puck that sticks to a locker, cupboard or cash box, feels when somebody moves, knocks or opens it, and tells you. It reports to a [home receiver](https://github.com/boodskap/lora-receiver) or a LoRaWAN gateway. You can print and build it yourself.

![The puck between the optional holder and the optional antenna pod](docs/images/puck.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!IMPORTANT]
> **This is a convenience, not a certified burglar alarm.** It can miss an opening, and it can report a harmless knock. Do not rely on it to protect valuables or people.

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.

## What it does

- **Tells you within seconds** when somebody handles the locker. It is always feeling, not only now and then.
- **Ignores a single bump.** It takes three movements within ten seconds, so one slam next door is not told.
- **Notices when it is taken away itself,** because pulling it off moves it too.
- **Keeps trying.** If nobody hears the news, it is sent again until it arrives.
- **Works on steel and wood.** Four magnets hold it on steel, and a stick-on holder is for everything else. Inside a steel locker, only the antenna goes out.
- **Comes off to charge.** Pull it off, open the rubber plug and use any USB-C cable and charger.
- **Runs 9 to 12 months on a charge.** That is [worked out, not measured](#battery-life).
- **Simple to build.** A small circuit board joins the parts, or you join two boards and two wires by hand. 73 × 42 × 31 mm.
- **Home receiver or LoRaWAN.** Each puck can use either, and you can switch it later without opening it. Both can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform.

```mermaid
flowchart LR
  A[Locker sensor] -- LoRa --> R[Home receiver]
  B[Locker sensor] -- LoRaWAN --> G[Gateway and network server]
  R --> D[Notice on display and web page]
  R -- home Wi-Fi --> S[Boodskap]
  G --> S
```

There is no solar panel, because lockers stand in dark places. A larger battery does the job.

## Contents

[Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly) · [Where to put it](#where-to-put-it) · [Using it](#using-it) · [How it decides](#how-it-decides) · [Battery life](#battery-life) · [LoRaWAN](#using-a-lorawan-gateway) · [Limits and cautions](#limits-and-cautions) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## How it fits together

![Cutaway of the puck on top of a steel locker](docs/images/cutaway.png)

![Exploded view of the puck with every part named](docs/images/exploded.png)

The magnets lie in pockets in the floor, behind 0.8 mm of plastic. The pictures are drawn from the 3D model. Small details on the bought boards are simplified, and the antenna, the wires and the optional holder are left out. The pictures show the puck with its [circuit board](#circuit-board). It can also be [wired by hand](#wiring), in the same case.

## Parts and cost

One puck costs about **₹2,500** in parts, plus about ₹200 for the case and assembly materials, before delivery. The circuit board and its small parts come on top. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves many sensors. Prices were seen in December 2026, and those marked "est." are estimates. DigiKey may add tax at checkout.

| Part | Qty | About ₹ |
|---|---|---|
| **Electronics and magnets** | | **2,500** |
| Seeed XIAO nRF52840 **Sense** ([DigiKey India](https://www.digikey.in/en/products/detail/seeed-technology-co-ltd/102010469/16652896)) | 1 | 1,490 |
| Seeed Wio-SX1262 for XIAO, LoRa radio ([Evelta](https://evelta.com/wio-sx1262-lora-module-for-xiao-seeed-studio)) | 1 | 617 |
| LiPo cell 103035, 3.7 V 1000 mAh, with protection board | 1 | 250 (est.) |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 1 | 39 |
| Neodymium disc magnet 10 × 2 mm ([Probots](https://probots.co.in/10mm-x-2mm-neodymium-magnet-disc.html)) | 4 | 96 |
| **Case and assembly** | | **200 (est.)** |
| PETG filament, about 60 g with the holder and the pod, and TPU filament, about 1 g | | 50 |
| M2.5 × 8 mm pan head screws | 4 | 10 |
| Epoxy glue, thin double-sided tape, foam tape, heat-shrink | | 140 |

- **It must be the Sense version.** The plain XIAO nRF52840 has no accelerometer.
- Check that a LoRa antenna for 865 MHz and pin headers come with the boards. If not, add about ₹150 (est.).
- For the circuit board: the [parts list](hardware/pcb/fabrication/shake_sensor_parts_list.csv), a lead with a JST PH 2-pin plug for the battery in place of the plug above, and two M2 × 5 mm screws. The price depends on the maker and is not included here.
- The optional holder needs 4 more magnets, about ₹96.
- For a puck inside a steel locker, a U.FL extension cable may be needed, about ₹150 (est.).
- No Indian shop with this exact cell in stock is confirmed yet. Any protected 3.7 V LiPo cell up to 35 × 30 × 12 mm should fit.

You also need a soldering iron, a USB-C cable and a USB charger.

## Printing

The STL files in [`hardware/stl`](hardware/stl) are already turned the right way up, and none needs supports. The two 3MF files hold whole plates, one for each material. [The STEP file](hardware/shake_sensor.step) and [the parametric source](hardware/source) are there for changes.

| File | Copies | Material |
|---|---|---|
| `tub`, `lid` | 1 each | PETG |
| `usb_plug_TPU` | 1 | TPU |
| `holder_optional` | 1, only for lockers that are not steel | PETG |
| `antenna_pod_optional` | 1, only for a puck inside a steel locker | PETG |

Use a 0.4 mm nozzle, 0.2 mm layers and 4 walls. **Print the lid with 6 walls and 50% infill,** and use well dried filament: its strength depends on how well the layers stick.

**These files belong together.** The puck became taller, and its magnets and USB opening moved, on 25 December 2026 at 23:45 India time. Do not mix them with earlier prints.

The first plate holds the two optional parts as well: delete what you do not need. The sellers do not state the size of the antenna. Measure yours before you print the pod, which has room for 14 × 60 mm, and change `antenna_w` and `antenna_l` in [`antenna_pod.part.txt`](hardware/source/antenna_pod.part.txt) if needed.

## Wiring

This is the way to build it by hand. The [circuit board](#circuit-board) below replaces it.

The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

| From | To |
|---|---|
| Battery +, through the plug | XIAO BAT+ pad |
| Battery −, through the plug | XIAO BAT− pad |
| Wio-SX1262 | plugs onto the XIAO's two pin rows |
| LoRa antenna | the small round socket on the Wio-SX1262 |

The BAT pads are under the XIAO: solder that lead before the radio board covers them. D0, D6 and D7 stay free.

**Cut pin D0 before you join the two boards.** The radio board ties D0 to 3V3 through 10 kΩ and has a button on it. This sensor does not use D0, but the cut never does harm, and other sensors of this family need it.

1. Find D0: the first pin on the left, with the XIAO's USB socket at the top.
2. Cut that pin flush with its black strip, so that it cannot enter the radio board.
3. Plug the boards together. With no battery and no USB, a meter must not show about 10 kΩ between D0 and 3V3 on the XIAO.

## Circuit board

The pictures of the board are [at the top of this page](#locker-shake-sensor).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. It adds protection against a battery plugged in the wrong way round, and two capacitors at the radio's supply. The movement sensor is still the one inside the XIAO **Sense**.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/shake_sensor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**Order it** with [`shake_sensor_gerbers.zip`](hardware/pcb/fabrication/shake_sensor_gerbers.zip): 2 layers, 1.6 mm thick, lead-free finish, 31.3 × 36.8 mm. The [parts list](hardware/pcb/fabrication/shake_sensor_parts_list.csv) and the [placement file](hardware/pcb/fabrication/shake_sensor_placement.csv) are for a maker who also fits the small parts. Fill in the shop's part numbers yourself, because we have not checked any. The [schematic](hardware/pcb/fabrication/shake_sensor_schematic.pdf) shows the circuit, and the folder [`hardware/pcb`](hardware/pcb) opens in KiCad 9.

It has one plug: BATTERY (JST PH, 2 pins), with + and − as marked.

1. Solder the small parts, or let the board's maker do it, and then the battery socket.
2. Solder a short stiff wire to each BAT pad under the XIAO, pointing straight down. Put the XIAO on with these wires through the two inner holes, + to +. Check that they touch nothing else, solder the 14 pins and then the two wires, and cut them short. D0 needs no cut here, because the board leaves it open.
3. Solder two 1 × 7 pin rows for the radio board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Cut everything that sticks out below the board to 1.5 mm or less. Two magnets lie right under it.
5. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
6. Power it from USB only at first, without the battery, and load the program. Then unplug USB, check the battery plug's + and − with a meter, and plug it in.

Measure your radio kit before you order. The height of the radio board's sockets (8.5 mm assumed), the thickness of both boards (1.2 mm) and the length of the pins are our estimates. In the 3D model the board fits the case with these sizes. The pictures of the radio boards are simplified.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/shake_sensor`, choose **Seeed XIAO nRF52840 Sense**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

The green light blinks once when the radio works. Five red blinks mean that the radio was not found. The receiver needs the version from 25 December 2026 or later to know this sensor.

## Assembly

Test everything on the table first: load the program, and see that the puck appears on the receiver's web page. Finish all soldering before the battery goes into the case. With the circuit board, follow its [own steps](#circuit-board) first.

1. Try each magnet on the locker's steel. For the puck alone the direction does not matter. With the holder, each pair must attract: check before you glue.
2. Glue the four magnets into the pockets in the tub's floor with epoxy, flush or lower. Let it cure fully, and then cover the two at the USB end with insulating tape, because metal pins come close to them. Keep magnets apart from each other while you work, because they snap together.
3. For a puck inside a steel locker, drill through the thin round spot in the tub's long side with a 4.5 mm drill, before anything else is in the case. Smooth the hole.
4. Lay the circuit board on its two posts and the low wall, with the USB socket at the opening, and fix it with two **M2 × 5 mm** screws. Longer ones can come through the floor. Wired by hand, the radio stack goes in the same corner instead, on **thin** double-sided tape. Thick foam would soak up the shaking. Try a cable before you fix it.
5. Stick the battery flat between the two fences, over the magnets, with foam tape. Its wires go over the top to the plug, and must not be pinched. Never press, bend or pierce it.
6. Stick the antenna flat along the middle of the lid, as far from the steel as it can be, or lead its cable out through the drilled hole.
7. Glue the rubber plug's peg into its small seat beside the opening.
8. Check the battery's + and − with a meter against the plug on the board. If they are swapped, change the plug one wire at a time, so that the two never touch. Plug it in and close the lid with the four side screws.

## Where to put it

| Locker | Where | Antenna |
|---|---|---|
| Steel, simplest | Outside, on top and towards the back, where nobody sees it | Under the puck's lid |
| Steel, hidden | Inside, on the shelf or the ceiling | Outside, in the pod |
| Wood or plastic | Inside, in the stick-on holder | Under the puck's lid |

- **Steel blocks the radio.** A puck shut inside a steel locker with its antenna will probably not be heard.
- **On the door** the puck feels an opening best, but a hard slam could shift it, because the magnets hold less against sliding. Use the holder there, stuck on with strong double-sided tape.
- Wipe the place first. Thick paint and thin steel weaken the magnets, so pull and shake the puck to see that it holds.

**The antenna pod**

1. Drill a 6 mm hole through the locker's top, if the locker is yours. Mind what is behind it, wear eye protection, and smooth the edge.
2. Line the hole with a piece of tube or heat-shrink, so that the edge cannot cut the cable.
3. Lead the antenna up into the pod and fix it there with foam tape, as near the tip as it goes. Stand the pod over the hole with double-sided tape, or with two M3 screws and nuts.
4. Leave enough cable inside to take the puck down for charging. **Never let the radio send without its antenna:** unplug the battery before you unplug the antenna.

## Using it

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The puck has its own card there, where you can name it.
2. Put the puck in its place within a minute after you switch it on or take it off the charger. It ignores movements for that minute.
3. Wait two minutes. Then open the locker, move something and close it. The card should say "Moved or knocked" within a few seconds.

**It cannot tell you from anybody else.** Your own openings are told too.

| What you see | What to do |
|---|---|
| It misses gentle openings | Raise `sensitivity` to 9 or 10, or move the puck nearer to the door |
| It reports people walking by or neighbours' doors | Lower `sensitivity` |
| One visit is told several times | Raise `hold_min` |

**To charge it,** pull it off, open the rubber plug and connect a USB-C cable. A full charge takes a night. While it charges, and for a minute after, it reports no movements.

### What it reports

| Name | Meaning |
|---|---|
| `disturbed` | yes when somebody handles the locker. The receiver shows it as a notice. It goes back to no 5 minutes after the last movement |
| `count` | how often that happened since the puck was switched on |
| `sensor_fault` | sent only when the accelerometer does not answer |
| `battery_mv`, `charging`, `battery_low` | its battery |

### Settings

They can be changed on the receiver's web page, from a LoRaWAN gateway and over USB. A change takes effect after the puck's next report.

| Name | At first | Meaning |
|---|---|---|
| `period_s` | 3600 | Seconds between the reports that say "still here". News does not wait for them |
| `sensitivity` | 8 | 1 to 10, where 10 feels the gentlest movements |
| `hold_min` | 5 | "Disturbed" stays yes for this many minutes after the last movement |

For USB, open the Arduino IDE's Serial Monitor with line ending "New Line" and type `help`. Close it and the puck starts again with the new settings.

## How it decides

The accelerometer stays on in its low-power mode and compares its readings 52 times a second, while the processor sleeps. When two readings in a row differ enough, it raises a signal and holds it. The program looks for that signal once a second.

- **Disturbed:** three of those looks within ten seconds saw a movement.
- **Over:** nothing moved for `hold_min` minutes, and the news has arrived.
- **How much counts:** readings should have to differ by about 0.19 g at sensitivity 8, 0.06 g at 10 and 2 g at 1. That is calculated and not checked on a board, and nobody has measured what a real locker does.

`wake_up.h` only feels movement and knows nothing about lockers. With `vibration.h` and `shake_math.h`, it can be copied unchanged into any other product with this board.

## Battery life

Expect to charge it **after 9 to 12 months**. That is an estimate for a new 1000 mAh cell at the home receiver. It has not been measured.

| Per day | About mAh |
|---|---|
| Sleeping, at 20 µA (at 50 µA) | 0.5 (1.2) |
| The accelerometer, always on, taken as 25 µA: check it in the chip's data sheet | 0.6 |
| 24 hourly reports | 0.2 |
| The cell's own loss, taken as 3% a month, and its protection board | 1.1 |
| **Together** | **2.4 (3.1)** |

This counts 85% of the cell's capacity. Every disturbance adds two reports. The receiver shows the battery and warns when it is low. LoRaWAN over a long distance uses more.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band. For another country, change `LORAWAN_REGION` in `config.h`, and check that your antenna and the home receiver's frequency are allowed there.

1. Connect the puck by USB and type `show` to see its DevEUI. Register it as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. Make the network server or Boodskap alert you when `disturbed` is true.

To change settings, send a downlink on port 1. The puck takes it after its next report, which can be an hour away.

| JSON, with the formatter | Bytes | What it does |
|---|---|---|
| `{"period_minutes": 360}` | `00 01 C0 D1 02` | Minutes between the usual reports, 1 to 720 |
| `{"sensitivity": 9}` | `00 29 12` | Feel gentler movements |
| `{"hold_min": 10}` | `00 20 14` | Stay "disturbed" for 10 minutes |
| `{"link": "receiver"}` | `02` | Go back to the home receiver |

The puck keeps within 30 seconds of sending a day, which is The Things Network's fair use limit. News may pass it: up to six messages at a time, and then one an hour.

## Limits and cautions

- **A convenience, not a burglar alarm.** It has no siren, no certificate and no guard behind it. A slow and careful opening, a flat battery, a jammed radio, or a receiver without power or internet can all keep the news from you. No news does not prove that nothing happened.
- **The strengths are guesses.** Lockers differ a lot, and no real one has been measured. Expect to adjust `sensitivity`.
- **Charging silences it.** Anybody who plugs a USB charger or power bank into the puck stops it from reporting movements. Being handled before that should already be told.
- **Steel and range.** Steel weakens the radio, also on the outside. Try the place before you decide on it.
- **Pull it off by its body, not by the lid.** In a simulation, the lid held twice a 40 N (4 kg) pull on its end in a typical print, but a poor print could break at about 30 N. The floor behind the magnets held 5.8 times a 40 N pull. No print has been tested.
- **Magnets.** Two or more swallowed magnets can cause serious injury. Glue them in fully, and keep loose ones away from children, pacemakers and other medical implants. Keep the puck away from cards with a magnetic stripe, old tapes and disks.
- **Only on what is yours.** In a school, office or gym, ask first. Tell the people who share the locker that it reports openings.
- **Battery.** Keep the puck off hot surfaces and out of lockers that stand in the sun. Do not use a swollen, dented or unprotected cell.
- **Water.** The case resists a splash. It is not watertight.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. Anyone in range could learn when the locker is opened. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the locker sensor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 225 x 145 x 85 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

**Untested so far:** the print, the wiring, the circuit board, the radio range on and in steel, what openings and knocks look like on real lockers, the magnets' grip on thin painted steel, and the battery life.

- **Record real lockers first:** steel and wood, opened gently and roughly, with doors slamming beside them. Set the limits from those recordings, and count the false notices over weeks.
- **A way to pause it** from the phone, so that your own openings are not told, and a warning when the puck has not been heard for a while.
- **A small siren,** if it should do more than tell.
- **One circuit board with its own certified radio module,** the accelerometer and the charger, in place of the two bought boards on [ours](#circuit-board). That would cut the cost and make the puck much flatter.
- **An antenna made for steel,** tuned in its pod on a metal plate.
- **Its own secret key for each unit,** in place of the one in `config.h`.
- **Standards to look at:** to be sold as an alarm it would have to meet standards such as IEC 62642 for intrusion systems, EN 50131 in Europe, and what insurers ask for. This design does not try to.
- **Approvals to look at in India:** WPC equipment type approval for the radio, and BIS certification for the lithium cell (IS 16046). Transport tests for lithium cells (UN 38.3) apply too. Other countries have their own, such as CE and FCC. Check the current rules with a test laboratory.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/shake_sensor`](firmware/shake_sensor) | The program. `shake_sensor.ino` and `locker_watch.h` are about lockers, `wake_up.h` feels the movements. `vibration.h` and `shake_math.h` come from the washing machine sensor. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, and the parametric source. [`hardware/pcb`](hardware/pcb) is the circuit board: KiCad project, files to order it, and `board.py`, which made it |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too.
