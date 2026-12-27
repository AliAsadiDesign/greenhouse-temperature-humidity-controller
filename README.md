# Digital Greenhouse Temperature & Humidity Controller

A complete electronic product development project designed and built for a client by **DIODE Engineering Group**.

## Project Overview

This digital controller monitors greenhouse temperature and relative humidity using an AM2301 sensor. It controls two independent relay outputs:

- **Humidity control:** switches a cold-fog humidifier on at the configured lower humidity threshold and off at the upper threshold.
- **Temperature control:** switches a ventilation fan or air cooler on at the configured upper temperature threshold and off at the lower threshold.

The controller includes a two-digit seven-segment display, status indicators, and a keypad for configuring the operating thresholds. If sensor communication is lost, both outputs are switched off until communication is restored.

## Main Features

- ATmega8A microcontroller
- AM2301 temperature and humidity sensor
- Two independent relay-controlled outputs
- Adjustable upper and lower control thresholds (hysteresis)
- Two-digit seven-segment display
- Six-button keypad and settings menu
- Sensor fault detection and automatic output shutdown
- Custom-designed two-layer PCB
- Laser-cut acrylic enclosure

## My Responsibilities

The complete product was independently developed, including:

- Electronic circuit and schematic design
- PCB design and layout using Altium Designer
- Embedded firmware development using CodeVisionAVR
- Mechanical enclosure design using CorelDRAW
- Preparation of files for laser cutting
- Final assembly and system integration

## Real-World Application

The completed controller was installed in an operating greenhouse and has been in practical use for several years.

## Project Documentation

**[Download the Engineering Portfolio (PDF)](https://raw.githubusercontent.com/AliAsadiDesign/greenhouse-temperature-humidity-controller/main/DIODE_Greenhouse_Controller.pdf?utm_source=chatgpt.com)**

## Project Gallery

The gallery below includes all nine project images. The filenames and paths match the files stored in the `images/` directory.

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

| Final product – operating display | Controller installed in greenhouse |
|:---:|:---:|
| <img src="images/5.jpg" alt="Controller operating display" width="100%"> | <img src="images/7.jpg" alt="Controller installed in greenhouse" width="100%"> |
| **7. Operating Display** | **8. Greenhouse Installation** |

### 9. Electronic Board – Operating Test

<p align="center">
  <img src="images/6.jpg" alt="Electronic board operating test" width="75%">
</p>

---

**DIODE Engineering Group**  
*Engineering Ideas into Reality*
