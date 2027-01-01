# Hardware Design

This folder contains the native Altium Designer files and the manufacturing output package for the greenhouse temperature and humidity controller.

The hardware was designed for a greenhouse application using an AM2301 temperature and humidity sensor. The controller operates two independent relay outputs: one for a cool-mist humidifier and one for a fan or cooler.

## Design Files

| File | Description |
|---|---|
| `temp_humi.PrjPcb` | Altium Designer project file. Open this file to access the project and its associated design documents. |
| `Sheet1.SchDoc` | Native schematic document. |
| `PCB2.PcbDoc` | Native PCB layout document. |
| [`PCB2.step`](PCB2.step) | 3D PCB model exported in STEP format for viewing and exchanging the board model with compatible CAD tools. |
| `Greenhouse_Controller_Gerber_NC_Drill_Rev1.zip` | Manufacturing output package containing Gerber files and the NC drill file. |

## 3D CAD Model

The repository also includes [`PCB2.step`](PCB2.step), a STEP-format 3D model exported from the PCB design. STEP is a widely supported neutral CAD exchange format and can be opened in many mechanical CAD applications for viewing and design coordination. The STEP file is a 3D exchange model; use the native Altium project and PCB document for editing the original PCB design.

## Hardware Overview

- **Application:** Greenhouse temperature and humidity control.
- **Sensor:** AM2301 temperature and humidity sensor.
- **Controller:** Microcontroller-based control circuit.
- **Outputs:** Two independently controlled relay outputs:
  - Cool-mist humidifier for humidity control.
  - Fan or cooler for temperature control.
- **Board supply:** 5 V DC.
- **Switched loads:** External AC loads switched through the relay contacts.
- **PCB construction:** Two-layer board with SMD and through-hole components.
- **Copper thickness:** 35 µm (1 oz nominal).

The relay output rating specified for this design is 10 A per output. The suitability of the board, relay contacts, connectors, wiring, and protection components for a particular load must be assessed for the actual operating conditions. This portfolio description is not a safety or compliance certification.

## Manufacturing Outputs

The manufacturing package is:

`Greenhouse_Controller_Gerber_NC_Drill_Rev1.zip`

It was generated using **Altium Designer 25.4.2** and includes Gerber plot files for the PCB layers, together with the NC drill data.

### NC Drill File

The drill data is included in the archive as:

`PCB2.TXT`

This file uses the Excellon NC drill format. Its header specifies metric units with leading-zero suppression (`METRIC,LZ`) and identifies the drill data as plated (`TYPE=PLATED`). The file defines 13 drill tools, with diameters ranging from 0.400 mm to 3.000 mm, and ends with the `M30` end-of-program command.

### Gerber and Drill Package Contents

The archive includes, among other generated outputs:

- Top and bottom copper layers.
- Top and bottom solder-mask layers.
- Top and bottom silkscreen layers.
- Board/mechanical and additional plotted layers.
- NC drill data (`PCB2.TXT`).
- Altium-generated reports and supporting output files.

The exact layer mapping and fabrication requirements should be confirmed with the PCB manufacturer before production. In particular, verify the board outline, plated-hole requirements, drill sizes, and any non-plated holes against the native PCB design.

## Opening the Native Design

1. Download or clone this repository.
2. Open `temp_humi.PrjPcb` in Altium Designer.
3. Open the schematic and PCB documents from the project.
4. If Altium reports missing libraries or linked resources, check the project paths and provide the required libraries or resources in your local environment.

## Design Previews and Documentation

- Schematic and PCB preview images are available in the repository's [`images`](../images/) folder.
- Project documentation is available in the [`Documents`](../Documents/) folder.
- Firmware source files are available in the [`Firmware`](../Firmware/) folder.

## Safety Note

The relay contacts switch external mains-voltage loads. Mains-voltage circuits can cause electric shock, fire, or equipment damage. Before fabrication or use, a qualified review should verify creepage and clearance distances, isolation, conductor and connector current capacity, relay ratings for the actual load type (including motor inrush), fusing and other protection, enclosure, and applicable local standards. Do not rely on the nominal relay rating alone as proof that the complete PCB assembly is safe for a given load.
