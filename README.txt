LED DISTANCE PHOTOMETRY - MIS Grade 11 · Project 06 (Arduino + BH1750)

Goal: compare light readings with an inverse-square model and explain departures from it.

What it does
- The Arduino reads a BH1750 light sensor over I2C (SDA A4, SCL A5) and sends a reading every
  0.18 s: B,<ms>,<raw>  (lux = raw / 1.2). It switches a low-power LED on D9 when the page sends
  L1 (on) or L0 (off). If the sensor is missing it says "# NOSENSOR" and keeps trying.
- At every distance the page measures DARK (LED off, room light only) and LIT (LED on), averages
  N readings each (default 10) and keeps LED ONLY = lit - dark. A value <= 0 is flagged "low signal".
- Model: the page fits E = k / d^2 (least squares), or E = k / (d + d0)^2 with the offset option,
  and shows the residuals (data - model, %) and the log-log slope (ideal -2), R^2 and mean |residual|.
- Distances: 3, 5, 7.5, 10, 12.5, 15, 20, 25, 30, 40, 50 cm (or type your own); repeat for more trials.
- Export: data CSV (distance_cm, trial, dark_lux, dark_sd, lit_lux, lit_sd, led_only_lux, readings,
  flag, source). Results are kept in the browser until you press Clear.

How to use
1. Install: wire the sensor and the LED, plug in the Arduino Uno and press "Install on Arduino"
   (no Arduino IDE, once per Arduino). The LED blinks twice = the program is running.
2. Connect (automatic after Install; next time press Connect). Check "sensor: OK".
3. Put the LED tip at 0 cm on the meter rule, the sensor window facing it at the same height,
   black baffles on both sides, dark mat underneath.
4. Slide the sensor to a distance, pick the same distance on the page and press "Measure this distance".
   Keep your hands and shadow away while it measures. Repeat for every distance.
5. Read the graph (lux vs distance and log-log), the residuals and the conclusion.
No Arduino / no sensor? Demo mode simulates the Arduino, the LED and the BH1750 (results marked DEMO).
"Sample data" loads demonstration readings (sample_photometry.csv) - not a real measurement.

Wiring (see wiring.jpg)
BH1750 (GY-302): VCC -> 5V (or 3.3V), GND -> GND, SDA -> A4, SCL -> A5, ADDR -> GND (address 0x23).
LED: D9 -> 1 kohm resistor -> LED long leg (+); LED short leg (-) -> GND.
Use long jumper wires so the LED and the sensor can sit on the meter rule.

Why the curve is not perfect (scientific note)
- Near field: very close up the LED is not a point, so the light does not grow as fast as 1/d^2.
- LED directionality: the LED shines mostly forward; tilt or misalignment changes the reading.
- Reflections from the table and walls add light far away; baffles and the dark mat reduce this.
- Far away the LED-only light is small compared with the room light, so the points get noisy.

Needs
- Chrome or Edge on a laptop, opened from the https link (GitHub Pages). Web Serial does not
  work from a file.
- Arduino Uno R3 (or a Nano with ATmega328P) for Install. Other boards: upload led_photometry.ino
  (uses the Wire library only).

Safety: low-power LED with a resistor (1 kohm, never under 220 ohm), USB power only, no lasers,
do not stare into the LED from close up. Do not connect or move wires while the Arduino is plugged in.

Files (upload all of them side by side, no folders)
index.html                the website
photometry_program.hex    the program the website installs (also inside index.html)
led_photometry.ino        the same program for the Arduino IDE
sample_photometry.csv     demonstration data for "Sample data"
wiring.jpg                wiring diagram + side view of the meter rule set-up
