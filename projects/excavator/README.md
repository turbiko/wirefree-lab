# Excavator — Wired to Wireless Conversion

Part of [WireFree Lab](../../README.md).

Convert a toy excavator with a wired remote control into a wireless-controlled toy using two ESP32-C6 microcontrollers, while preserving its original functions, motors and mechanical construction wherever possible.

**Status:** In development.

## Objectives

- Replace the nine-wire control cable with a direct wireless link.
- Reuse the original remote control inputs and excavator mechanisms where practical.
- Transmit control commands securely and confirm their reception.
- Translate received commands into the appropriate motor control signals.
- Stop movement automatically when communication is lost.
- Build a simple working prototype before introducing additional complexity.

## System architecture

```mermaid
flowchart LR
    subgraph Remote["Remote control"]
        A["Original buttons / switches"] --> TX["ESP32-C6 TX"]
    end
    subgraph Excavator["Excavator"]
        RX["ESP32-C6 RX"] --> D["Motor control circuitry"]
        D --> M["Original motors"]
    end
    TX -->|Control commands| RX
    RX -->|Acknowledgements| TX
```

The transmitter (TX) reads the remote control inputs. The receiver (RX) validates incoming messages and controls the excavator. ESP-NOW is the initial wireless communication approach, without an external Wi-Fi access point.

Each unit requires an appropriate power supply; the final power circuit will be determined after inspecting the original electronics.

## Hardware

| Component | Quantity | Notes |
| --- | ---: | --- |
| ESP32-C6 development board | 2 | One TX and one RX |
| Original remote control | 1 | Reuse the controls and enclosure if practical |
| Original toy excavator | 1 | Existing motors and mechanical assembly |
| Motor control circuitry | TBD | Reuse or replace after electrical diagnostics |
| Power supplies | TBD | Determine voltage, current and battery requirements |
| Wiring and connectors | As needed | Select after mapping the original interface |

The existing remote control cable has nine wires. Their individual functions, electrical levels and relationship to the motors have not yet been established. The number of wires does not necessarily correspond to the number of motors or commands.

Record wiring diagrams, measured values and component selection under `hardware/`. Do not assign GPIO pins or select motor drivers until the electrical interface is understood.

## Firmware

| Role | Source | Responsibility |
| --- | --- | --- |
| TX | [tx.ino](firmware/tx/tx.ino) | Read inputs, encode commands, send packets and process acknowledgements |
| RX | [rx.ino](firmware/rx/rx.ino) | Validate commands, control outputs, send acknowledgements and implement failsafe |

Use Arduino sketches for the initial implementation. The exact board profile, toolchain version and required dependencies should be documented once verified against the actual hardware.

Common functionality may later be moved into the shared WireFree library in `../../libraries/WireFree/src/`.

## Communication protocol

The initial design uses paired ESP32-C6 boards communicating directly through ESP-NOW.

Planned requirements:

- Identify the transmitter and receiver.
- Enable encrypted communication between the paired devices.
- Define a compact, versioned control message.
- Include a sequence number to detect duplicate or stale commands.
- Return an application-level acknowledgement linked to the received sequence number.
- Send the current control state periodically, including the neutral state.
- Reject invalid or unexpected messages.

The final packet layout, transmission interval, acknowledgement timeout and failsafe timeout will be established during development. Acknowledgement confirms packet acceptance, not physical motor movement.

## Development stages

### 1. Board diagnostics and role assignment

- [ ] Verify both ESP32-C6 boards, serial interfaces and firmware upload.
- [ ] Identify each board and assign TX/RX roles.
- [ ] Record board identification and communication parameters.

### 2. Wireless communication

- [ ] Establish direct TX-to-RX communication.
- [ ] Configure encrypted communication.
- [ ] Send test packets and verify reception.
- [ ] Implement application-level acknowledgements.
- [ ] Check behavior when either unit restarts or communication is interrupted.

### 3. Original control interface and command mapping

- [ ] Inspect the remote control and excavator electronics before disconnecting the cable.
- [ ] Identify the functions of all nine wires and measure relevant electrical parameters.
- [ ] Identify remote control actions and the corresponding motor behavior.
- [ ] Define a command table with neutral, active and conflicting input states.
- [ ] Implement TX input reading and command generation.

### 4. Motor control and failsafe

- [ ] Determine whether the original motor control circuitry can be reused.
- [ ] Select suitable drivers or interface circuitry if needed.
- [ ] Map valid commands to motor outputs.
- [ ] Ensure outputs start in a stopped state.
- [ ] Automatically stop movement when valid control updates cease.
- [ ] Require a fresh neutral command before allowing movement after a connection loss or reset.

### 5. Integration and functional testing

- [ ] Integrate TX into the remote control and RX into the excavator.
- [ ] Verify each original action and supported simultaneous actions.
- [ ] Verify normal release-to-stop behavior.
- [ ] Verify safe stop after transmitter shutdown, receiver restart and invalid packets.
- [ ] Document final wiring, firmware configuration and test results.

Extended range, interference and channel-failover testing are optional future work, not requirements for the first working prototype.

## Minimum viable prototype

The first version is considered functional when:

1. Both units establish a direct, encrypted wireless link.
2. TX sends commands and receives confirmation from RX.
3. All mapped original remote control functions operate correctly without the control cable.
4. RX stops motion when valid commands are no longer received.
5. The excavator does not resume motion unexpectedly after communication is restored.
6. Basic wiring and test results are documented.

## Project structure

```text
excavator/
├── docs/
├── firmware/
│   ├── rx/
│   │   └── rx.ino
│   └── tx/
│       └── tx.ino
├── hardware/
│   ├── bom/
│   ├── datasheets/
│   ├── pcb/
│   └── schematics/
├── logs/
├── media/
│   ├── photos/
│   └── youtube/
├── README.md
└── tests/
```

- `docs/` — project-specific architecture, command mapping and protocol details.
- `firmware/` — transmitter and receiver firmware.
- `hardware/` — bill of materials, datasheets, PCB files and circuit diagrams.
- `logs/` — diagnostic measurements, development notes and test logs.
- `media/` — photographs and video production assets.
- `tests/` — test procedures and acceptance checks.

## Safety and limitations

Use only appropriately rated motor control and power circuitry. Never connect motor loads directly to microcontroller GPIO pins. Disconnect power before modifying the original wiring, and initially test outputs with motors safely disconnected or the moving parts secured.

The communication-loss failsafe is a basic hobby-device safeguard, not a certified safety system.

The exact motor count, nine-wire pinout, power requirements and final circuit are pending hardware diagnostics. No performance or completed test results are claimed at this stage.

## License

See the [repository license](../../LICENSE).
