# Embedded Systems at NDSU

Course archive for North Dakota State University's ECE 376 embedded systems
course. This repository contains PIC18 C/assembly projects, MPLAB-generated
build artifacts, MATLAB analysis scripts, laboratory documentation, and a
term-project implementation.

## Repository layout

- `ECE 376 Coding files/` - source code and generated MPLAB project files.
  - `HW3 and 4/` through `HW 13/` - homework exercises.
  - `Demo/` - LCD and counter demonstrations.
  - `Term Project/` - reverse-beeper vehicle safety project.
  - `Tools to Run Program/` - demo source, firmware, and Windows/MPLAB tools.
- `ECE 376 Project-Test Docs/` - homework PDFs and Word documents, test
  solutions, photographs, project reports, and demonstration media.

## YouTube Link for Assignment/Project Videos
- https://www.youtube.com/@joshpfaff1340/shorts 

## Term project

The term project is a reverse-beeper system for a PIC18 microcontroller. It
uses:

- An ultrasonic sensor to measure distance through Timer0, Timer1, and CCP1.
- A speaker or beeper with distance-dependent beep intervals.
- A 16x4 LCD to display the measured distance.
- Eight NeoPixel LEDs to indicate red, yellow, green, or off states.
- A PIC18 microcontroller, with the source configured for the course board
  and peripherals.

The main source is
[TermProject.c](ECE%20376%20Coding%20files/Term%20Project/TermProject.c), and
the LCD helper routines are in
[LCD_PORTD.c](ECE%20376%20Coding%20files/Term%20Project/LCD_PORTD.c).
Generated HEX and MPLAB project files are included alongside the source.

The term-project folder also contains STL files for the electronics enclosure
and ultrasonic-sensor holder.

## Homework topics

The coursework includes topics such as:

- PIC18 C and assembly programming
- Digital I/O and push buttons
- LCD output and serial communication
- Timers and interrupts
- Pulse-width modulation
- Capturing ultrasonic distance measurements
- MATLAB frequency-response and filter analysis

MATLAB exercises are located in `HW 13/` and in the later homework folders
under `ECE 376 Coding files/`.

## Building and running

The code was originally built with MPLAB IDE 8 and its PIC C18/HCPIC18
toolchain. A Windows-only demo/tool archive is included under
`ECE 376 Coding files/Tools to Run Program/`.

Typical workflow:

1. Install the MPLAB IDE and HCPIC18 compiler from the included tools, if
   they are not already available.
2. Open the relevant `.mcp` MPLAB project file.
3. Build the project to produce a `.hex` file.
4. Use the included PIC Flash Tool or another compatible programmer to load
   the HEX file onto the target PIC18 board.

The repository includes prebuilt `.hex`, `.cof`, object, listing, map, symbol,
and startup files. These are preserved for reference and may belong to a
specific compiler/MPLAB environment.

> The source and project files are educational artifacts and may require
> hardware configuration, pin assignments, compiler settings, or libraries
> from the original course setup.
