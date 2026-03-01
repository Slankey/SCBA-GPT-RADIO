# SCBA-GPT-RADIO — TS3 SCBA / Radio Plugin (scaffold)

This repository contains a fresh scaffold for a TeamSpeak 3 plugin that applies
subtle radio/SCBA processing to captured voice. Use this as the starting point
for development — it intentionally uses conservative defaults so PTT/VAD still
works with the plugin enabled.

Build with CMake (generate a Visual Studio solution on Windows). See the
`CMakeLists.txt` and `src/` for the plugin implementation and DSP helpers.

Default behavior:
- Bandwidth limiting (300–3000 Hz)
- Light presence EQ
- Transparent saturator by default (user increases `crunch` to add warmth)
- Optional digital decimation artifact controlled by menu/hotkey

Next steps: tune parameters, integrate the full TeamSpeak SDK, and add a Qt
settings UI if desired.

