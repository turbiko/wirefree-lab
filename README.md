# WireFree Lab

An embedded systems lab for converting devices with wired remote controls into wireless-controlled devices, testing wireless communication, and developing reusable control firmware.

The main idea is to replace the control cable with a wireless communication link while preserving the original functionality of the device. Wherever practical, the original motors, mechanics and remote control enclosure are reused.

The first project is the conversion of a toy excavator from wired to wireless remote control.

## Projects

| Project | Description | Status |
| --- | --- | --- |
| [Excavator](projects/excavator/README.md) | Convert a toy excavator with a wired remote control into a wireless-controlled toy. | In development |

## General architecture

Each conversion may use a transmitter (TX) and a receiver (RX).

```mermaid
flowchart LR
    A["Remote control inputs"] --> B["TX microcontroller"]
    B <-->|Wireless link| C["RX microcontroller"]
    C --> D["Motor drivers / control circuits"]
    D --> E["Original motors and actuators"]
```

- **TX:** reads the control inputs and sends commands.
- **RX:** receives and validates commands, then controls the device.
- **Wireless link:** transfers commands and, where required, acknowledgements or telemetry.
- **Control electronics:** translate commands into electrical signals appropriate for the original hardware.

## Design principles

- Preserve the original device functionality wherever possible.
- Reuse existing components when practical.
- Keep the hardware and firmware simple, modular and maintainable.
- Use validated commands and authenticated wireless communication; encrypt traffic where supported.
- Implement a safe stop if communication is lost or invalid.
- Document wiring, protocols, hardware limitations and test results.
- Prefer incremental development and testing over unnecessary complexity.

## Hardware and software

The hardware and communication technology are selected according to each project's requirements.

The excavator project starts with two ESP32-C6 boards using a direct wireless connection, with ESP-NOW as the initial communication approach. Other projects may use different microcontrollers, communication protocols or motor drivers.

## Development workflow

1. Inspect the original device and identify its control signals, power requirements and actuators.
2. Select the transmitter and receiver hardware.
3. Establish and test wireless communication, including command validation and acknowledgement.
4. Define the command format and map the original remote control inputs.
5. Implement the receiver-side control logic and communication-loss failsafe.
6. Integrate the electronics with the original device and test its functionality.
7. Document the results, known limitations and possible improvements.

## Repository structure

```text
wirefree-lab/
├── CHANGELOG.md
├── docs/
│   ├── architecture/
│   ├── protocols/
│   ├── security/
│   └── standards/
├── experiments/
│   ├── channel-failover/
│   ├── espnow-connectivity/
│   ├── espnow-encryption/
│   └── motor-control/
├── libraries/
│   └── WireFree/
│       └── src/
├── LICENSE
├── projects/
│   └── excavator/
│       ├── docs/
│       ├── firmware/
│       │   ├── rx/
│       │   │   └── rx.ino
│       │   └── tx/
│       │       └── tx.ino
│       ├── hardware/
│       │   ├── bom/
│       │   ├── datasheets/
│       │   ├── pcb/
│       │   └── schematics/
│       ├── logs/
│       ├── media/
│       │   ├── photos/
│       │   └── youtube/
│       ├── README.md
│       └── tests/
├── README.md
└── scripts/
```

| Path | Purpose |
| --- | --- |
| `docs/` | Shared architecture, communication protocols, security guidelines and engineering standards. |
| `experiments/` | Isolated prototypes and technical validation before integration into projects. |
| `libraries/WireFree/src/` | Shared firmware components intended for reuse across projects. |
| `projects/` | Individual device conversions with their own firmware, hardware documentation, logs, media and tests. |
| `scripts/` | Development and automation utilities. |
| [CHANGELOG.md](CHANGELOG.md) | Repository-level change history. |
| [LICENSE](LICENSE) | Repository licensing terms. |

## Experiments

| Experiment | Objective |
| --- | --- |
| `espnow-connectivity` | Establish direct TX/RX communication and validate command delivery. |
| `espnow-encryption` | Evaluate encrypted and authenticated communication between paired devices. |
| `channel-failover` | Investigate recovery from communication problems related to wireless channels. |
| `motor-control` | Validate motor drivers and the mapping of commands to actuator signals. |

These are experiment objectives, not claims of completed or validated functionality.

## Shared library

The `libraries/WireFree/src/` directory is intended for reusable firmware components, such as:

- Wireless communication and peer management.
- Command encoding, decoding and validation.
- Acknowledgements and message handling.
- Communication timeouts and failsafe logic.

Project-specific hardware configuration, GPIO mappings and device behavior belong in the individual project firmware. Shared components should be extracted from validated experiments or working projects when reuse is justified.

## Safety

Before modifying a device, disconnect its power supply and verify the function of each wire. Use motor drivers and power circuitry rated for the actual load. Do not connect motors directly to microcontroller GPIO pins.

Test the communication-loss failsafe before operating moving parts. These projects are intended for hobby and educational use, not safety-critical applications.

## License

See [LICENSE](LICENSE) for the applicable licensing terms.
