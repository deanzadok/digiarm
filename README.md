# DigiArm: An Anthropomorphic 3D-Printed Prosthetic Hand with Enhanced Dexterity for Typing Tasks

Official code repository for [https://arxiv.org/abs/2503.17846](https://arxiv.org/abs/2503.17846).

<img src="materials/hand_on_piano.jpg" alt="DigiArm hand on piano" width="158"/>  <img src="materials/demo.gif" alt="DigiArm typing demo" width="420"/>

*Left: The DigiArm prosthetic hand on a piano. Right: A demo showing the hand performing keyboard typing in real time, worn by a user.*

## Overview

DigiArm is a low-cost, lightweight, 3D-printed robotic prosthetic hand specifically engineered for enhanced dexterity with electronic devices such as a computer keyboard or piano, as well as general object manipulation. The hand features:

- **Four independently actuated fingers** with underactuated cable-driven mechanisms
- **An active thumb** with a single DOF for pressing and grasping
- **A manual splay mechanism** for adjustable finger spacing (adduction/abduction) across five discrete positions
- **A dual-axis wrist** providing ulnar/radial deviation and pronation/supination
- **7 DOFs** in total, controlled via an ESP32 + Teensy 4.1 wireless controller

The complete system weighs 648g (including batteries) and costs approximately $250.

## Repository Structure

- **[mechanical_design/](mechanical_design/)** — 3D-printable STL files, SolidWorks CAD source files, assembly photos, and a complete [Assembly Manual](mechanical_design/assembly_manual.md) for building the hand.
- **[controller_design/](controller_design/)** — Electronics and controller design for operating the hand.
- **[materials/](materials/)** — Images and media used in this README.

## Getting Started

To build the DigiArm hand, please refer to the **[Assembly Manual](mechanical_design/assembly_manual.md)** for step-by-step instructions, including parts lists, tools, materials, and detailed photo guides.

### Bill of Materials

To reproduce the DigiArm, you will need the following electronics and components. The 3D-printed parts and mechanical materials (filament, fishing line, screws, etc.) are listed in the [Assembly Manual](mechanical_design/assembly_manual.md).

#### Motors (7 total)

| Qty | Component | Specs | Used for |
|-----|-----------|-------|----------|
| 4 | [Micro metal gear DC motor with encoder](https://www.pololu.com/product/5188) | 6V, 1:75 gear ratio | Fingers (index, middle, ring, little) |
| 1 | [Micro metal gear DC motor with encoder](https://www.pololu.com/product/5190) | 6V, 1:100 gear ratio | Thumb |
| 1 | [Micro metal gear DC motor with encoder](https://www.pololu.com/product/5190) | 6V, 1:100 gear ratio | Wrist ulnar/radial deviation |
| 1 | [Micro metal gear DC motor with encoder](https://www.pololu.com/product/5194) | 6V, 1:210 gear ratio | Wrist pronation/supination |

All motors are miniature high-power carbon brush DC motors with incremental encoders and 6-pin connectors (PWM, direction, and encoder communication).

> **Recommendation:** Order backup units for the motors. These motors can burn out if exposed to more than 6V input, which can happen during development or wiring mistakes.

#### Motor Cables

The cable length depends on how far the controller sits from the hand. Measure the distance in your setup before ordering. In our setting, the controller was mounted close to the wrist, so we used:

| Qty | Component | Length | Used for |
|-----|-----------|--------|----------|
| 5 | [6-pin cable for micro metal gear motors](https://www.pololu.com/product/4767) | 25 cm | Fingers (4) + thumb (1) |
| 2 | [6-pin cable for micro metal gear motors](https://www.pololu.com/product/4766) | 16 cm | Wrist motors (yaw + roll) |

#### Controller Electronics

| Qty | Component | Description |
|-----|-----------|-------------|
| 2 | ESP32 development board | One on the hand (receives commands via ESP-NOW and forwards to Teensy) and one as the external transmitter (input device) |
| 1 | Teensy 4.1 | Main motor controller — closed-loop position control via SPI encoders and PWM motor driving |
| 1 | 74HC154DW 4-to-16 line decoder | SPI multiplexer for selecting between 7 encoders |
| 2 | 3.7V rechargeable Li-ion batteries | Power supply (7.4V total, ~165g combined) |
| 7 | [6-pin motor connectors](https://www.pololu.com/product/4772) | One per motor for PWM, direction, and encoder signals. We used custom connectors in our circuit, but the Pololu breakout board is recommended if you are building your own. |
| 7 | [DC motor driver](https://www.pololu.com/product/4038) | One per motor. We used custom motor drivers in our circuit, but this off-the-shelf driver is recommended if you are building your own. |

To see the exact components we used in our circuit, please refer to the circuit design diagrams in [`controller_design/circuits_design/`](controller_design/circuits_design/).

#### Tools

- 3D printer — we used a Bambu Lab X1 Series (FDM). Any FDM printer with sufficient resolution should work.
- Nippers / flush cutters
- Soldering iron and solder
- Flat file
- Screwdriver (small Phillips/flathead)
- Pliers (needle-nose recommended)
- Hot glue gun

For circuit schematics and wiring details, see the [Controller Design README](controller_design/README.md).

## Citing

If this repository helped your research, please consider citing:

```
@article{zadok2025digiarm,
  title     = {DigiArm: An Anthropomorphic 3D-Printed Prosthetic Hand with Enhanced Dexterity for Typing Tasks},
  author    = {D. Zadok and T. Naamani and Y. Bar-Ratson and E. Barash and O. Salzman and A. Wolf and A. M. Bronstein and N. Krausz},
  journal   = {arXiv},
  volume    = {abs/2503.17846},
  year      = {2025}
}
```

## Acknowledgments

The mechanical design of the hand was developed by Tom Naamani, Yuval Bar-Ratson, and Elisha Barash.
The controller circuit was designed by Roman Shamsutdinov and the Electronics and Software Lab.
We thank the subjects who participated in the creation of the dataset.

We also thank [Haifa3D](https://www.haifa3d.com/), a non-profit organization providing self-made 3D-printed assistive solutions, for their support throughout this research.
This work was supported by the David Himelberg Foundation, the Wynn Family Foundation, the Israel Science Foundation (ISF) grant no. 1834/24, and the Israeli Ministry of Science & Technology grants no. 7458 and 8774.

## Contact

For questions or issues, please open a GitHub issue or contact Dean Zadok at [deanzadok@campus.technion.ac.il](mailto:deanzadok@campus.technion.ac.il).

## License

Apache License 2.0 — see [LICENSE](LICENSE) for details.
