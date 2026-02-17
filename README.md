# ETH-T1 Tester

A cross-platform test tool for 100BASE-T1 and 1000BASE-T1 automotive Ethernet communication.

## Features

- **Multi-speed support**: 100BASE-T1 (100 Mbps) and 1000BASE-T1 (1 Gbps)
- **Multiple interfaces**: PCAN, SocketCAN, SLCAN
- **Test modes**: TX Only, RX Only, Bidirectional
- **Real-time statistics**: Throughput, packet loss, latency
- **Visual charts**: Throughput history graph
- **Cross-platform**: Windows, Linux, macOS

## Architecture

```
eth-t1-tester/
├── core/           # C library (DLL/SO/Dylib)
│   ├── include/    # Public API headers
│   └── src/        # Implementation
├── app/            # Qt GUI application
│   └── src/        # Qt widgets
└── tests/          # Unit tests
```

## Building

### Prerequisites

- CMake 3.16+
- C11 compiler (for core)
- Qt 5.15+ or Qt 6 (for app)

### Build Steps

```bash
mkdir build && cd build
cmake ..
cmake --build .
```

### Platform-specific Notes

**Windows:**
- Requires Visual Studio 2019+ or MinGW-w64
- Qt with MSVC or MinGW matching your compiler

**Linux:**
- Install Qt development packages: `sudo apt install qtbase5-dev libqt5charts5-dev`
- SocketCAN support requires Linux kernel headers

**macOS:**
- Install Qt via Homebrew: `brew install qt@6`
- May need to specify Qt path: `-DCMAKE_PREFIX_PATH=/opt/homebrew/opt/qt@6`

## Usage

1. Connect your T1 hardware (PCAN-USB, SocketCAN interface, etc.)
2. Launch ETH-T1 Tester
3. Select speed (100/1000 Mbps) and device
4. Click "Connect"
5. Configure test parameters and start

## API

The core library provides a C API for integration:

```c
#include "eth_t1_api.h"

// Initialize
eth_t1_init();

// Create handle
eth_t1_handle_t handle = eth_t1_create(ETH_T1_SPEED_100);

// Connect
eth_t1_connect(handle, "can0");

// Run test
eth_t1_start_test(handle, ETH_T1_TEST_BIDIR, 10000, 1500, 0);

// Cleanup
eth_t1_destroy(handle);
eth_t1_cleanup();
```

## License

MIT License
