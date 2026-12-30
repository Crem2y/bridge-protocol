# Bridge Protocol

[![Version](https://img.shields.io/github/v/release/Crem2y/bridge-protocol?label=version&logo=github&color=blue)](https://github.com/Crem2y/bridge-protocol/releases/latest)
[![Build test](https://github.com/Crem2y/bridge-protocol/actions/workflows/build_test.yml/badge.svg)](https://github.com/Crem2y/bridge-protocol/actions/workflows/build_test.yml)

A lightweight, transport-agnostic packet communication library for embedded systems, written in C++.

Originally developed for communication between multiple MCUs in [Pico Console V2](https://github.com/Crem2y/pico-console-v2), Bridge Protocol has been separated into an independent library for use across different hardware and software platforms.

## Features

- Transport-independent architecture
- Multiple independent protocol instances
- Byte-stream parsing using a state machine
- Command and payload-based communication
- Independent TX and RX message queues
- XOR checksum validation
- Callback-based command handling
- No dynamic memory allocation within the protocol core
- No MCU SDK or operating system dependencies

## Architecture

```
         Application
              |
      Command Handler
              |
       Bridge Protocol
       ┌─────────────┐
       │ TX/RX Queue │
       │ Encoder     │
       │ Parser      │
       └─────────────┘
              |
     Transport Interface
              |
    UART / SPI / Virtual FIFO / ...
```

Bridge Protocol handles packet encoding, decoding, and message queues independently of the underlying transport.

The application provides transport functions and defines its own command IDs and payload formats.

## Packet Format

| Field | Size | Description |
|---|---:|---|
| Header | 1 byte | `0xAA` |
| Command | 1 byte | Application-defined command ID |
| Payload Size | 1 byte | Payload length |
| Payload | 0–16 bytes | Application-defined data |
| Checksum | 1 byte | XOR of command, payload size, and payload |
| Tail | 1 byte | `0x55` |

The default packet size ranges from 5 to 21 bytes.

## Integration

Add this repository as a Git submodule.

```bash
git submodule add https://github.com/Crem2y/bridge-protocol.git lib/bridge_protocol
```

Add the library to your CMake project.

```cmake
add_subdirectory(lib/bridge_protocol/src)

target_link_libraries(${PROJECT_NAME} PRIVATE
    bridge_protocol
)
```

Include the header in your application.

```cpp
#include "bridge_protocol.hpp"
```

## Basic Usage

### Initialization

```cpp
bridgeProtocol bridge;

bridge.init();
```

### Transport Interface

Implement the following four transport functions for your platform.

```cpp
int transport_readable(void);
int transport_read(uint8_t* buf, size_t size);
int transport_writable(void);
int transport_write(const uint8_t* data, size_t size);
```

Register the transport interface.

```cpp
bridge_transport_t transport = {
    transport_readable,
    transport_read,
    transport_writable,
    transport_write
};

bridge.set_transport_handler(&transport);
```

### Command Handler

```cpp
void command_handler(const bridge_msg_t* msg) {
    // Handle received commands and payloads.
}

bridge.set_cmd_handler(command_handler);
```

### Sending a Message

```cpp
uint8_t payload[] = {0x12, 0x34, 0x56};

bridge.send(0x01, sizeof(payload), payload);
```

### Processing

Call the following functions periodically from your application.

```cpp
while (1) {
    bridge.process_io();
    bridge.dispatch_rx();
}
```

`process_io()` handles transport I/O and packet processing.

`dispatch_rx()` invokes the registered command handler for received messages.

## Examples

| Example | Description |
|---|---|
| `pc_loopback` | Communication between two bridge instances using virtual FIFOs |

### Building the PC Example

```bash
cmake -S examples/pc_loopback -B build
cmake --build build
```

Run the generated `pc_loopback` executable.

Expected output:

```
B: received command 0x01
A: received command 0x02
```

## Current Limitations

- Partial writes are not supported by the protocol core.
- The transport must provide sufficient writable capacity before transmitting a packet.
- Concurrent access requires external synchronization.
- Automatic acknowledgment and retransmission are not implemented.

## Applications

- [Pico Console V2](https://github.com/Crem2y/pico-console-v2)
- [Pico Console V2 Southbridge](https://github.com/Crem2y/pico-console-v2-sb)

## License
- This project is licensed under the MIT License.
- See [LICENSE](./LICENSE) for details.
