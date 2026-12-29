# Voice and chat extension

LuxonServer remains the transport and room authority. The optional `luxon-voice-chat` game plugin assigns two application-specific Realtime events:

- `210`: reliable room/direct text relay.
- `211`: unreliable encoded voice-frame relay.

See [the plugin README](../plugins/luxon-voice-chat/README.md) for build commands, payload recommendations, rate limits, and client responsibilities.

**Protocol limitation:** these are custom Realtime data events. They are not Photon Chat/Photon Voice service implementations. A stock client that calls the separate Photon Chat or Photon Voice SDK APIs will not become compatible by adding this plugin alone.
