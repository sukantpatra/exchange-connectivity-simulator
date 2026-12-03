# Exchange Connectivity Simulator

A work-in-progress C++20 educational exchange connectivity simulator using POSIX sockets.

## Current scope

- TCP order-entry server and client with acknowledgment messages
- Thread-per-client handling on the TCP server
- UDP market-data sender and receiver (unicast)
- UDP multicast market-data sender and receiver

This project is developed incrementally while studying low-latency networking concepts. It is **not** production exchange connectivity software, and latency measurements or Linux compatibility have not yet been established.

## Suggested source layout

```text
src/
  OrderEntryServer.cpp
  TradingClient.cpp
  MarketDataServer.cpp
  MarketDataClient.cpp
```

Keep the implementations you have tested locally. Source filenames and build instructions will be updated as the simulator evolves.

## Build on macOS

For a standalone source file, for example:

```sh
clang++ -std=c++20 -Wall -Wextra -pthread src/OrderEntryServer.cpp -o OrderEntryServer
```

Compile the other executables in the same way by replacing the source and executable names. Run servers and clients in separate terminal windows.

## Networking used in exercises

| Connection | Address | Port |
| --- | --- | --- |
| TCP order entry | `127.0.0.1` | `6000` |
| UDP unicast market data | `127.0.0.1` | `5000` |
| UDP multicast market data | `239.10.10.1` | `5000` |

Multicast exercises use the loopback interface and are intended for testing on one host.

## Planned features

- Unified trading client receiving market data and submitting orders
- Explicit TCP message framing and binary messages
- Redundant market-data feeds and sequence gap detection
- Non-blocking I/O
- Measured latency and throughput benchmarks

## License

No license has been selected yet.
