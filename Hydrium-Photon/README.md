# Hydrium-Photon

Hydrium-Photon is the real-time networking component planned for Hydrium. It is kept separate from LuxonServer's existing source and is scaffolded as a C++20/ENet project.

## Scope

- ENet over UDP as the transport layer.
- A clean boundary for connecting Hydrium's existing Node.js HTTP/API services.
- Separate service modules for Realtime, Chat, and Voice.
- Configuration through environment variables; no credentials committed.

This initial commit is project scaffolding only. It does not claim Photon Realtime, Photon Chat, or Photon Voice wire-protocol compatibility yet. Protocol behavior must be implemented from permitted public specifications and independently collected black-box observations, not copied from proprietary implementations.

## Requirements

- CMake 3.24+
- C++20 compiler
- ENet development package

## Build

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
./build/hydrium-photon
```

On Windows, run `build\\Release\\hydrium-photon.exe` when using a multi-config generator.

## Layout

- `src/main.cpp` — process entry point and ENet lifecycle.
- `src/config/` — runtime configuration.
- `src/transport/` — ENet transport boundary.
- `src/services/` — Realtime, Chat, and Voice service boundaries.
- `config/` — safe example configuration.
