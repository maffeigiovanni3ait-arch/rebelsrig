# REBELS Rig

Pedaliera per basso in un plugin (Rebels Under Rain). Tre canali in parallelo sommati in un unico bus, come un rig reale registrato in DAW.
Formati: VST3 e Standalone (Windows, Mac), AU (Mac, per Logic Pro e GarageBand).

## Catena
Ingresso -> **COMP / PITCH** (compressore e poi pitch shifter, in serie) -> tre canali:
- **BLU** (principale): DRIVER DI -> DUAL PREAMP (canale clean + canale drive con taglio dei bassi e blend) -> cabinet
- **ROSSO** (bassi puliti + distorsione in parallelo): X-OVER DRIVE -> (cabinet opzionale)
  bassi sotto la frequenza "Low Freq" compressi e puliti, alti sopra "High Freq" distorti
- **GIALLO** (DI): segnale pulito, oppure quello del DRIVER DI, oppure entrambi
Il **BUS MIX** a destra ha fader, mute, solo e inversione di fase per ogni canale, il master e le scelte di cabinet.

## Cabinet
Per ogni canale blu/rosso: Off, due cabinet integrati ("Cab A" 4x10, "Cab B" 8x10, caratteri indicativi) oppure **IR**:
carica un file WAV con LOAD IR (il percorso viene salvato nel progetto). Nessun IR e' incluso nel plugin.

## Latenza
Con il pitch shifter spento la latenza e' zero. Con il pitch acceso il plugin dichiara circa 35 ms alla DAW (compensazione automatica).

## Build
GitHub Actions (Actions -> Build REBELS Rig -> Run workflow) produce `REBELS-Rig-Setup.exe` (Windows) e `REBELS-Rig.pkg` (Mac).
Test del motore: `cmake -S . -B build -DRIG_BUILD_TESTS=ON && cmake --build build --target RigTest && ./build/RigTest_artefacts/Release/RigTest`
