# DUAL-BOARD-EMBEDDED-MONITORING-SYSTEM-
This repository contains the STM32CubeIDE project files for a high-performance Dual-Core Embedded Monitoring System based on the STM32H755 Nucleo-144. The Board 1 contains all the data processing ( Cortex-M7) and the transmitter code (Cortex-M4).The Board 2 contains the receiver code.

## Overview

This project implements a dual-board embedded monitoring system that acquires internal temperature data periodically, performs local processing, and exchanges information between cores and boards using the **STM32H755ZIQ NUCLEO** platform.

The system utilizes a **multi-tier communication architecture** encompassing on-chip inter-processor communication and inter-board communication. It facilitates data exchange between the **Cortex-M7** and **Cortex-M4** cores, as well as between the two NUCLEO boards.

---

## Table of Contents

- [System Requirements](#system-requirements)
- [Architecture](#architecture)
- [Core Responsibilities](#core-responsibilities)
- [User Commands](#user-commands)
- [Communication](#communication)
- [Hardware](#hardware)

---

## System Requirements

| Requirement | Responsible Core |
|---|---|
| Periodically sample the STM32H755ZI core temperature | Cortex-M7 |
| Maintain 1-minute running average, minimum, and maximum values since start | Cortex-M7 |
| Encode and transmit data via Ethernet | Cortex-M4 |
| Listen for and handle user commands | Cortex-M4 |
| Decode and display values on secondary board via UART3 | Secondary Board |

---

## Architecture

The system follows a **distributed architecture** with clearly separated responsibilities:

- **Primary Board** — Dedicated to data acquisition and processing.
- **Secondary Board** — Serves as the user interface node, interconnected via an M4-managed Ethernet gateway.

Communication is handled across two layers:

- **On-chip:** Cortex-M7 ↔ Cortex-M4 via shared RAM
- **Inter-board:** STM32H755ZIQ NUCLEO Board 1 ↔ Board 2 via Ethernet (M4-managed)

---

## Core Responsibilities

### Cortex-M7 — Data Acquisition & Processing

- Reads temperature data from the MCU's internal temperature sensor periodically.
- Performs necessary ADC conversions on the raw sensor data.
- Computes and maintains:
  - **1-minute running average**
  - **Minimum value** since start
  - **Maximum value** since start
- Writes processed data to **shared RAM** for Cortex-M4 access.
- Responds to instructions received from Cortex-M4 (e.g., reset statistics, change sampling rate).

### Cortex-M4 — Command Processing & Communication

- Reads processed data from shared RAM.
- Handles all **user-initiated commands** from the four onboard buttons.
- Sends instructions to Cortex-M7 via shared memory flags.
- Manages **Ethernet communication** to the secondary board.
- Acts as the gateway between the processing core and the external interface.

---

## User Commands

The system exposes four hardware buttons, each mapped to a distinct function:

### 1. Start / Stop Acquisition
- Starts or stops periodic temperature data acquisition on the Cortex-M7 core.
- Implemented by setting control flags in shared memory.

### 2. Request Instant Data Transmission
- Alerts the Cortex-M7 to immediately prepare the latest average value.
- Simultaneously triggers the data transmission task on the Cortex-M4.

### 3. Reset Statistics
- Clears minimum, maximum, and average values stored in shared memory.
- Flushes the queue buffer on the Cortex-M7.

### 4. Change Sampling Interval
- Cycles through preset sampling rate values:

| Preset | Interval |
|---|---|
| 1 | 0.5 seconds |
| 2 | 1 second |
| 3 | 5 seconds |
| 4 | 10 seconds |
| 5 | 20 seconds |
| 6 | 30 seconds |
| 7 | 60 seconds |

---

## Communication

### On-Chip (Cortex-M7 ↔ Cortex-M4)

- Shared RAM is used as the primary inter-processor communication medium.
- Control flags in shared memory coordinate start/stop, reset, and sampling rate changes.
- Processed temperature statistics (average, min, max) are written by M7 and read by M4.

### Inter-Board (Board 1 ↔ Board 2)

- The Cortex-M4 manages an **Ethernet link** between the two NUCLEO boards.
- The secondary board receives data over this link and displays it via **UART3**.

---

## Hardware

| Component | Details |
|---|---|
| Microcontroller | STM32H755ZIQ |
| Board | NUCLEO-H755ZI-Q (×2) |
| Processing Core | ARM Cortex-M7 |
| Communication Core | ARM Cortex-M4 |
| Temperature Sensor | Internal MCU sensor |
| Inter-board Interface | Ethernet |
| Display Interface | UART3 |
| User Input | 4× onboard push buttons |

![Hardware Interfacing Diagram](docs/hardware_diagram.jpeg)
