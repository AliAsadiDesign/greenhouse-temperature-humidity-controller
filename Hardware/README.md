# Hardware Design

This folder contains the original electronic design files for the greenhouse temperature and humidity controller. The schematic, PCB layout, and Altium Designer project are provided so that the hardware design can be reviewed and, where appropriate, further developed.

## Design Files

| File | Description |
|---|---|
| `temp_humi.PrjPcb` | Altium Designer project file. Open this file to access the project and its associated design documents. |
| `Sheet1.SchDoc` | Schematic document containing the circuit design. |
| `PCB2.PcbDoc` | PCB document containing the printed circuit board layout. |

## Hardware Overview

- **Application:** Greenhouse temperature and humidity control.
- **Sensor:** AM2301 temperature and humidity sensor.
- **Controller:** Microcontroller-based control circuit.
- **Outputs:** Two independently controlled relay outputs: one for a cool-mist humidifier and one for a fan or cooler.
- **Board supply:** 5 V DC.
- **Switched loads:** The relay contacts switch external AC loads.

The PCB is a two-layer design and uses a combination of SMD and through-hole components.

## Opening the Design

1. Download or clone the repository.
2. Open `temp_humi.PrjPcb` in Altium Designer.
3. Open the schematic and PCB documents from the project.
4. If Altium reports missing libraries or linked resources, check the project paths and provide the required libraries or resources in your local environment.

The files in this folder are the native Altium design documents, not manufacturing-ready Gerber and NC drill outputs. Manufacturing files should be generated and checked from the project before fabrication.

## Design Previews and Documentation

- Schematic and PCB preview images are available in the repository's [`images`](../images/) folder.
- The project overview and supporting engineering documentation are available in [`Documents`](../Documents/).

## Notes

This repository is intended to present the design as an engineering portfolio project. The relay outputs are connected to mains-voltage loads; any review, modification, testing, or fabrication must include appropriate electrical isolation, clearances, protection, and verification for the intended application. The information in this repository should not be treated as a substitute for a qualified safety assessment.
