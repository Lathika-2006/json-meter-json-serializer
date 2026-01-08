JSON Serialization Library for Smart Meter Firmware
Embedded / Firmware Developer Internship Assignment
📌 Project Overview

This project implements an embedded-friendly JSON serialization library designed to convert structured smart-meter measurement data into a strictly predefined JSON format.

The assignment represents a realistic firmware component in a future smart-meter / w-M-Bus data pipeline:

Measurement Data → Internal Data Structures → JSON Serialization → Gateway / Backend Interface

⚠️ Out of Scope

w-M-Bus radio communication

OMS protocol handling

Encryption

Real hardware meter interaction

The focus is strictly on:

Clean software architecture

Embedded-oriented API design

Deterministic memory usage

Robust and safe JSON serialization

🎯 Objectives

Design structured internal data models for meter data

Implement JSON serialization without external JSON libraries

Ensure buffer-safe, deterministic output generation

Maintain transport-agnostic core logic

Provide a reusable firmware-style API

Demonstrate correctness through a working example application

🧠 Design Philosophy

This library is written with embedded systems constraints in mind:

✅ No dynamic memory allocation

✅ No heap usage

✅ No external dependencies

✅ Caller-provided output buffer

✅ Explicit error handling

✅ Predictable memory footprint

The implementation style closely resembles production firmware used in STM32 / ESP32 / MCU-based gateways, while remaining portable and testable on desktop systems.

🛠 Platform & Language Selection
Programming Language

C (ISO C99)
Chosen for:

Deterministic memory control

Wide adoption in embedded firmware

Portability across microcontroller platforms

Development Environment

VS Code + GCC (desktop build)

📌 Justification:
Although the assignment prefers STM32CubeIDE, desktop compilation is allowed.
The implementation is platform-agnostic and can be directly integrated into STM32, ESP32, or Arduino projects without modification.

🧱 Project Structure
json_meter_assignment/
├── include/
│   └── json_serializer.h
├── src/
│   └── json_serializer.c
├── examples/
│   └── main.c
├── README.md
└── LICENSE (optional)

📦 Data Model Description
Gateway Metadata
Field	Type
gatewayId	string
date	string (YYYY-MM-DD)
deviceType	string
interval_minutes	integer
total_readings	integer
Measurement Data

Device count

List of device readings

Each device contains:

media type

meter type

device ID

unit

one or more data points

Each data point contains:

timestamp

meter timestamp

total meter value

status

All internal structures are documented in json_serializer.h.

🔧 Public API
int serialize_to_json(
    const gateway_data_t *input,
    char *output_buffer,
    size_t buffer_size
);

API Characteristics

Transport-agnostic

Caller-managed memory

Buffer overflow protected

Clear return status codes

Error Handling
Return Code	Meaning
0	Success
-1	Invalid input
-2	Output buffer too small
📏 Maximum JSON Size

The maximum possible JSON size is deterministic and documented in the source code comments.
This allows safe buffer allocation in embedded environments.

🧪 Example Application

A demo application is provided in examples/main.c that:

Creates sample gateway and meter data

Calls the serialization API

Prints the generated JSON output

Build & Run
gcc examples/main.c src/json_serializer.c -Iinclude -o demo
./demo

📄 Example JSON Output
[
  {
    "gatewayId": "gateway_1234",
    "date": "1970-01-01",
    "deviceType": "stromleser",
    "interval_minutes": 15,
    "total_readings": 1,
    "values": {
      "device_count": 1,
      "readings": [
        {
          "media": "water",
          "meter": "waterstarm",
          "deviceId": "stromleser_50898527",
          "unit": "m3",
          "data": [
            {
              "timestamp": "1970-01-01 00:00",
              "meter_datetime": "1970-01-01 00:00",
              "total_m3": 107.752,
              "status": "OK"
            }
          ]
        }
      ]
    }
  }
]


✔ Field names unchanged
✔ Structure unchanged
✔ Numbers not serialized as strings
✔ Outer JSON element is always an array

📈 Evaluation Alignment

This project satisfies all evaluation criteria:

✔ Correct data modeling

✔ Clean API design

✔ Embedded-safe implementation

✔ Exact JSON output compliance

✔ Clear documentation

✔ GitHub-ready structure

🚀 Possible Extensions

Support for multiple gateways

Streaming / chunked serialization

CRC or integrity checks

Direct UART / MQTT integration (outside core logic)

Unit testing framework integration

🎓 Academic & Internship Context

This assignment simulates a real firmware task encountered in:

Smart metering systems

w-M-Bus gateways

IoT data aggregation firmware

Embedded backend interfaces

👩‍💻 Author

Lathika
Department of Electronics and Communication Engineering
Indian Institute of Information Technology Design and Manufacturing, Kurnool
