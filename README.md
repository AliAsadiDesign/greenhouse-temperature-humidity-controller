# Digital Greenhouse Temperature & Humidity Controller

A custom-designed digital controller for greenhouse temperature and relative-humidity management. The device was developed and built as a client project by **DIODE Engineering Group**.

## Project Overview

The controller measures greenhouse temperature and relative humidity using an **AM2301 sensor** and operates two independent relay outputs:

- **Humidity control:** switches a cool-mist humidifier according to configurable humidity thresholds.
- **Temperature control:** switches a ventilation fan or cooler according to configurable temperature thresholds.

The controller uses upper and lower setpoints (hysteresis) to manage each function. A two-digit seven-segment display, status indicators, and a six-button keypad provide operating information and access to the settings menu.

If communication with the sensor is lost, the controller switches both relay outputs off and displays an error. Normal operation resumes after the sensor connection is restored.

## Main Features

- AM2301 temperature and relative-humidity sensing
- Two independent relay-controlled outputs
- Adjustable upper and lower temperature and humidity thresholds
- Hysteresis-based control
- Two-digit seven-segment display
- Six-button keypad and settings menu
- Sensor communication fault detection
- Automatic shutdown of both outputs following sensor failure
- Custom two-layer PCB with SMD and through-hole components
- 5 V DC control-board supply
- Custom laser-cut acrylic enclosure

## My Role and Responsibilities

I carried out the complete design and development work for this project, including:

- Electronic circuit design and schematic capture
- PCB layout and design using Altium Designer
- Embedded firmware development using CodeVisionAVR
- Sensor interface and control-logic implementation
- Mechanical enclosure design using CorelDRAW
- Preparation of laser-cutting files
- PCB and enclosure assembly
- System integration, testing, and commissioning

The project was produced as a client order. The design and implementation work listed above was completed by me.

## Hardware Specifications

| Item | Specification |
|---|---|
| Sensor | AM2301 |
| Control-board supply | 5 V DC |
| PCB | Two-layer |
| Copper thickness | 35 µm nominal |
| Component technology | SMD and through-hole |
| Outputs | 2 independent relay outputs |
| Specified relay output rating | 10 A per output |
| Switched loads | External AC loads, such as a fan/cooler and a cool-mist humidifier |
| Enclosure | Laser-cut acrylic |

The stated relay rating is a component/output specification, not a certification of the complete PCB assembly for every load. Actual suitability depends on the relay model, load characteristics (including motor inrush), PCB layout, connectors, wiring, protection, enclosure, and applicable safety requirements.

## Real-World Application

The completed controller was installed in an operating greenhouse and has been in practical use for several years. This field use provided practical experience beyond schematic and PCB design.

## Repository Contents

| Folder / File | Contents |
|---|---|
| [Hardware](Hardware/) | Native Altium project, schematic, PCB layout, hardware notes, and manufacturing outputs |
| [Firmware](Firmware/) | Firmware source and related project files |
| [Mechanical](Mechanical/) | Mechanical design notes and enclosure information |
| [Documents](Documents/) | Engineering project PDF and English user manual |
| [images](images/) | Project photographs, design previews, and schematic image |

### Key Documents

- [Engineering Project Portfolio (PDF)](Documents/DIODE_Greenhouse_Controller.pdf)
- [User Manual (English)](Documents/User_Manual_EN.pdf)
- [Hardware Design README](Hardware/README.md)
- [Firmware README](Firmware/README.md)
- [Mechanical Design README](Mechanical/README.md)
- [Gerber and NC Drill package](Hardware/Greenhouse_Controller_Gerber_NC_Drill_Rev1.zip)

## Project Gallery

### Mechanical Design and PCB

| Mechanical enclosure layout | PCB – component side |
|:---:|:---:|
| <img src="images/1.jpg" alt="Mechanical enclosure layout" width="100%"> | <img src="images/2.jpg" alt="PCB component side 3D view" width="100%"> |
| **1. Mechanical Design** | **2. PCB Component Side** |

| PCB – bottom side | Circuit schematic |
|:---:|:---:|
| <img src="images/3.jpg" alt="PCB bottom side 3D view" width="100%"> | <img src="images/Schematic%20Prints_1.jpg" alt="Circuit schematic" width="100%"> |
| **3. PCB Bottom Side** | **4. Circuit Schematic** |

| PCB routing and composite drawing | Final product – front view |
|:---:|:---:|
| <img src="images/Composite%20Drawing_1.jpg" alt="PCB routing and composite drawing" width="100%"> | <img src="images/4.jpg" alt="Completed controller front view" width="100%"> |
| **5. PCB Routing** | **6. Final Product** |

### Operation and Installation

| Operating display | Controller installed in greenhouse |
|:---:|:---:|
| <img src="images/5.jpg" alt="Controller operating display" width="100%"> | <img src="images/7.jpg" alt="Controller installed in greenhouse" width="100%"> |
| **7. Operating Display** | **8. Greenhouse Installation** |

### Electronic Board – Operating Test

<p align="center">
  <img src="images/6.jpg" alt="Electronic board operating test" width="75%">
</p>

## Manufacturing Files

The [Hardware folder](Hardware/) includes a ZIP archive of Gerber plot files and NC drill data generated with **Altium Designer 25.4.2**. The NC drill data is provided in Excellon format as `PCB2.TXT` inside the archive.

Before fabrication, the board manufacturer should verify the layer mapping, board outline, drill data, plated-hole requirements, and any non-plated holes against the native PCB design.

## Safety Notice

The relay contacts switch external mains-voltage loads. Mains-voltage circuits can cause electric shock, fire, or equipment damage. Before fabrication or use, a qualified review should verify electrical isolation, creepage and clearance distances, conductor and connector current capacity, relay suitability for the actual load type, protective devices, enclosure, and applicable local standards. The project files and stated ratings are not a substitute for a formal safety or compliance assessment.

---

**DIODE Engineering Group**  
*Engineering Ideas into Reality*
