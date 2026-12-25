"""Locker shake sensor board for its own puck. x and y are the case's own (as in tub.part.txt)."""
from boardkit import Board, run
b = Board("shake_sensor", "Locker shake sensor board",
          outline=[(2.6, -18.4, .8), (33.9, -18.4, .6), (33.9, 18.4, .6), (2.6, 18.4, .8)],
          holes=[(6.0, -15.0, 2.2), (6.0, 15.0, 2.2)],
          texts=[("LOCKER", 5.0, -7.6, {"rot": 90, "size": 0.8}), ("SHAKE", 6.4, -7.6, {"rot": 90, "size": 0.8})],
          notes=["No sensor on this board: the accelerometer is inside the XIAO nRF52840 Sense. It must be the Sense version.",
                 "Pins as in shake_sensor.ino: D0, D6 and D7 stay free."])
b.core(xiao=(22.5, 9.3), wio=(22.5, -9.3), rot=-90, d0=None, d6=None, d7=None)
b.battery(plug=(6.4, 5.4), plug_rot=90, fet=(22.0, -9.3), res=(22.0, -5.6))
b.radio_caps(c10u=(28.5, -5.6), c100n=(28.5, -9.3), rot10=90, rot100=90)
run(b)
