# Phase-Shifted LED Blinking Using AVR Timer1

## Live Simulation

[▶ Run Simulation on Wokwi](https://wokwi.com/projects/484210484220506113)

Open the simulation and click the Play button to observe two LEDs blinking at 1 Hz with a 90° phase difference, generated entirely through Timer1 hardware output compare.

## Objective

Generate two 1 Hz square waves with a 90° phase difference using the hardware output compare functionality of AVR Timer1 in CTC mode, without using software delays or interrupt service routines.

## Hardware and Simulation

| Component | Specification | Quantity |
|-----------|---------------|----------|
| Development Board | Arduino Uno (ATmega328P) | 1 |
| LED | Red | 2 |
| Resistor | 1 kΩ | 2 |
| Clock Frequency | 16 MHz | — |
| Simulation Platform | Wokwi | — |
## Pin Configuration

| Arduino Pin | AVR Pin | Alternate Function |
|-------------|---------|--------------------|
| D9 | PB1 | OC1A |
| D10 | PB2 | OC1B |

## Timer Configuration

| Parameter | Value |
|-----------|-------|
| Timer | Timer1 (16-bit) |
| Operating Mode | CTC (Mode 4) |
| Prescaler | 256 |
| OCR1A | 31249 |
| OCR1B | 15624 |
| Output Compare Mode | Toggle on Compare Match |

## Mathematical Calculations

### Timer Clock Frequency

Timer frequency = CPU frequency / Prescaler

= 16,000,000 / 256

= 62,500 Hz

### Timer Resolution

Timer tick duration = 1 / 62,500

= 16 µs

### Compare Match A

Compare interval = (OCR1A + 1) × Timer tick duration

= (31249 + 1) × 16 µs

= 500 ms

Since the output toggles every 500 ms, one complete cycle takes 1 second.

Output frequency = 1 Hz

### Compare Match B

Compare Match B occurs halfway through each timer counting cycle.

Compare position = (OCR1B + 1) × 16 µs

= (15624 + 1) × 16 µs

= 250 ms

Both outputs toggle once per timer counting cycle.

### Phase Difference

Phase difference = (Time difference / Signal period) × 360°

= (250 / 1000) × 360°

= 90°

## Register-Level Implementation

| Register / Bit | Purpose |
|----------------|---------|
| DDRB | Configure PB1 and PB2 as outputs |
| WGM12 | Select CTC mode |
| COM1A0 | Toggle OC1A on compare match |
| COM1B0 | Toggle OC1B on compare match |
| OCR1A | Define the timer TOP value |
| OCR1B | Define the secondary compare point |
| CS12 | Select a prescaler of 256 |
| TCNT1 | Initialize the timer counter |

## Working Principle

1. Timer1 increments every 16 µs.
2. When the counter matches OCR1B, OC1B toggles.
3. When the counter matches OCR1A, OC1A toggles.
4. The counter returns to zero and repeats the counting cycle.
5. Both outputs maintain the same frequency with a 90° phase difference.

All output transitions are handled directly by the timer hardware.

## Expected Output

| Parameter | OC1A | OC1B |
|-----------|------|------|
| Frequency | 1 Hz | 1 Hz |
| Duty Cycle | 50% | 50% |
| Toggle Interval | 500 ms | 500 ms |

The two LED signals are separated by 250 ms, corresponding to a phase difference of 90°.

## Key Learning Outcomes

- Understanding 16-bit hardware timers.
- Configuring CTC mode through direct register manipulation.
- Calculating prescalers and compare register values.
- Generating square waves through hardware output compare.
- Understanding phase relationships between periodic signals.
- Generating periodic outputs without CPU intervention after initialization.

## Author

Pradip Kumar Sahoo  
Electronics and Communication Engineering  
NIT Durgapur
