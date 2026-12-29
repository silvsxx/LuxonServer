# LuxonServer room chat + voice extension

This plugin adds **application-defined in-room chat and voice data channels** to LuxonServer. Both channels travel over the server's existing Photon Realtime **ENet/UDP GameServer connection**. No extra UDP listener or second server process is introduced.

## Event contract

| Event | Purpose | Delivery | Channel | Limit |
|---|---|---|---:|---:|
| `210` | Text chat | Reliable | 0 | 20 events / 10 s / actor |
| `211` | Voice frame relay | Unreliable | 0 | 80 events / s / actor |

Normal Luxon room routing is retained: room-wide, interest-group, and actor-list recipients are still selected by the Realtime event request. The authenticated actor identity is supplied by Luxon in the event metadata; clients must not trust a sender ID embedded in message payloads.

### Suggested payloads

Chat event 210: a Realtime Hashtable with `version`, `text`, and an optional client-generated message ID. Use reliable RaiseEvent delivery.

Voice event 211: a Realtime Hashtable with `version`, `codec` (for example `opus`), `sequence`, and `frame` (encoded audio bytes). Use unreliable RaiseEvent delivery. The Unity client owns microphone capture, encoding, jitter buffering, decoding and playback.

Keep payloads small. This plugin does not decode Opus, provide a jitter buffer, or validate codec-specific frame contents. A production client should cap text and encoded frame sizes before sending.

## Build the complete LuxonServer checkout

Initialize the required Luxon git submodule:

```sh
git submodule update --init --recursive
```

Configure with the built-in static plugin system enabled:

```sh
cmake -S . -B build \
  -DLUXON_SERVER_ENABLE_PLUGINS=ON \
  -DLUXON_PLUGINS=plugins/luxon-voice-chat
cmake --build build --config Release
```

On Windows PowerShell, the same configure command can be entered on one line:

```powershell
cmake -S . -B build -DLUXON_SERVER_ENABLE_PLUGINS=ON -DLUXON_PLUGINS=plugins/luxon-voice-chat
cmake --build build --config Release
```

## Enable the plugin for a room

Luxon loads game plugins requested in the Realtime room-creation request. The room creator must include this exact plugin name in the room's `Plugins` list:

```text
luxon-voice-chat
```

Adding the plugin to the build does not silently attach it to every room.

## Compatibility boundary

This is **not** a drop-in implementation of the standalone Photon Chat or Photon Voice products. It relays app-defined event 210/211 payloads inside a Realtime room. Stock Photon Chat/Voice SDK calls and their separate service protocols are not implemented by this extension.

A Unity client must send and receive these custom Realtime events and implement its own chat UI and voice codec/playback pipeline. This extension does not create cross-room chat channels, message history, moderation services, Photon Voice authentication/negotiation, or an independent audio relay topology.

## Resource and safety notes

- Chat is rate-limited per actor at 20 events per 10 seconds.
- Voice is rate-limited per actor at 80 events per second.
- Rate-limit state is removed when the actor leaves the room.
- Voice events are unreliable by design; lost frames are expected and must be handled by the client jitter buffer.
- Keep existing Luxon GameServer UDP/ENet ports reachable. This plugin does not open additional ports.
