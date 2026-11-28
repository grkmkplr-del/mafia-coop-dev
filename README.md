# Mafia: The City of Lost Heaven: Co-op

> **Source code of the Mafia co-op mod.** Project page and player-facing patch notes: [grkmkplr-del/mafia-coop](https://github.com/grkmkplr-del/mafia-coop).

A story co-op mod for *Mafia: The City of Lost Heaven* (2002). The host plays the story as Tommy and runs every mission script. The second player joins the same mission and sees the same world, the same NPCs, cars and police, and can fight, drive and ride along.

**Status:** 🚧 Work in progress, current build **probe 0.601**. Full development history in [CHANGELOG.md](CHANGELOG.md).

---

## What the mod does

- **Lobby in the main menu.** "Host/Join Game" line under Quit: the host picks a name and port and creates the server, the other player joins with the host's IP and port. New Game or Load Game (the host sends its save to the client) from the host lobby starts both games together.
- **Cutscenes together.** A cutscene starts on both sides at the same time and is skipped only when both players press skip.
- **Two players, one mission.** The host runs the mission scripts; on the client they are gated off and the host's effects (objectives, cutscenes, world state) are replayed.
- **Players see each other.** Position, rotation and full skeleton animation of the other player (puppet), with the weapon model in hand.
- **Mission NPCs** are owned by the host and streamed to the client: movement, animation, health, death.
- **Combat.** Hits from the client reach the host's enemies and the other way round. Enemies react to both players. Shared game over and **Retry** on both sides.
- **World items.** Ground weapons and pickups are shared: what one player takes is gone for the other. Doors are synced.
- **Weapon sharing.** Players can throw weapons to each other and pick them up; weapons can be shared between players.
- **Cars.** Full car state (position, physics, damage, locks, picklock) synced. Either player can drive, the other can **ride as passenger**. Garage cars included.
- **Own mission car.** When a mission seats the player in a car, the client gets its own copy beside the host's and drives it. AI chase cars are streamed from the host.
- **Dialogues.** NPC subtitles replayed on the client; during conversations the client stands beside the host with its controls locked.
- **ESC does not pause** the world (needed for co-op).
- **Co-op HUD** (being tested): name and health over the other player's head, other player on the TAB map.
- **Co-op saves** in `savecoop\` (being tested), separate from single-player saves.
- **Checkpoints.** Client-first checkpoints count (detector / area fixes); the host holds the scene fade until both are in the checkpoint area.
- **Keys.** T chat, F3 host Retry, F6 co-op help, F9 teleport to Salieri's bar, F10 teleport to the other player.
- **Story progress.** All missions tested and fixed. Online play over the internet works (small momentary glitches depending on the connection).
- **Network smoothing.** Traffic, police cars, NPCs and the peer's car are shown from short buffers (100 ms back on the sender clock); cars are driven by speed / yaw correction with the driver's controls instead of being snapped.
- **Networking.** Host by IP with a port opened by hand, or "Auto port (UPnP)" on the host page (the mod maps the UDP port on the router and shows the external IP).
- **Release package.** `mafia-coop/`: Ultimate ASI Loader (dinput8.dll), coop_probe.asi, a minimal coop.ini and DO_NOT_SKIP.txt with the install steps.
- **Tougher enemies.** AITUNE (host): enemy reactions / sight / hearing / shooting 1.0, energy x2.0 (x1.4 in the last mission; off in mise11-vila and mise18-pristav). Enemies hear the client's shots (SHT1).
- **Sync status (owner):** pedestrians, enemies, trams fully synced; foot police only partly. Many missions need their own fixes (scene-specific ticks keyed by script names).
- **Chat and help.** T opens an in-game chat, F6 shows the co-op keys.
- **Client saves.** Mission autosaves are written on both sides; the client's own inventory, health (CLSAVE, .cl) and car (CLCAR, .cc) are kept with the host's saves and restored on load / Retry; inventory push / pop synced across mission changes.
- **Police sync.** Pool cops seated in the host's police cars, traffic police cars streamed, police cars keyed by the host's pointer (no clones).
- **Race mission.** Host authority: only the host's race counts (the host must finish first). The client gets its own race car beside the host's and drives freely with the AI cars (streamed from the host), without times. F3 restarts the race.
- **Dogs** streamed from the host (being tested).
- **Scene changes together.** The host waits at an exit until both players are there; the car you drove or rode in comes along through the load.
- **Traffic.** Host traffic and car paint are mirrored on the client. Stealing a traffic car and pulling the driver out work on both sides.
- **Pedestrians.** Street pedestrians mirrored with the same skins, states (walking, crouching, lying) and deaths. Client hits on pedestrians reach the host.
- **Police.** The host's police react to the client's crimes and drawn weapons and can arrest the client; handcuff icon and crime text on the client; arrest with shared Retry; police pool and roadblock cops mirrored, also after a Retry.
- **Mission / story co-op** as a whole: in progress.

## Limitations (current build)

- **Tested on one PC only.** Since 0.161 the host listens on `0.0.0.0:<port>` (UDP, default 27801) and the client connects by IP, but every test so far ran two copies on the same PC. No UPnP: the host may need to forward the UDP port.
- Target build only: Steam *Mafia* (app 40990), `Game.exe` SHA-256 `303eb95ee2de3433511ce0cb518921dcb96b62b0f64ebfcc436723ff5083f298`. The mod checks the exact bytes at its hook sites and stays off on any other build.
- People can walk through mirrored traffic cars on the client.
- Hurt animations of pedestrians shot by the client do not play on the host (deaths do).
- Police reaction to client crimes is still being worked on.

## Testing setup

1. Use a **separate test copy** of the game, never the Steam install.
2. Install Ultimate ASI Loader in the test copy and put `coop_probe.asi` and `coop.ini` into `<game>\scripts\`.
3. Start two copies of the test game side by side; the first one hosts from the main menu lobby, the second joins.
4. Logs: `<game>\scripts\coop_probe.log`.

### coop.ini

Section `[coop]`. Main keys: `windowed`, `width`, `height` (per-copy window, never written to the registry), `port` (default 27801), `role` (-1 = auto), `position_ms`, `log_commands`. Feature switches (1 = on): `puppet`, `npc`, `items`, `traffic`, `peds`, `passenger`, `replay`, `gate`. See `probe.c`, search for `cfg(`.

## Building from source

No Windows SDK needed: clang/lld 18.

```sh
cd mod
./build.sh
```

`build.sh` makes import libraries from the `.def` files with `llvm-dlltool`, compiles `probe.c` for `i686-pc-windows-msvc` (freestanding, no CRT) and links `coop_probe.asi` with `lld-link`.

## Project structure

```
mod/            source: probe.c (the whole mod), effects.h, .def import lists, build.sh, coop.ini
mod/backup_0.xxx/  later builds (and source snapshots) kept by version
backup/         known-good builds (.asi) and source snapshots (.c) of earlier versions
mafia-coop/     the release package: ASI loader, coop_probe.asi, coop.ini, recommended Widescreen Fix, DO_NOT_SKIP.txt
```

## Third-party code

The release package includes Ultimate ASI Loader (dinput8.dll) and the optional Mafia Widescreen Fix (behar / ThirteenAG's Widescreen Fixes Pack); they are not part of the mod. The mod itself is written from scratch against the game's own functions, found with Ghidra. Public research notes from coop-anything PR #172 were used as a map; no code was copied.

## License

[MIT](LICENSE) © 2026 Görkem Köprülü. You may use, change and share the code; keep the copyright notice and the license with it.

The third-party files in the release package (`mafia-coop/dinput8.dll`, Ultimate ASI Loader; `mafia-coop/scripts/Mafia.WidescreenFix.*`, Widescreen Fixes Pack) keep their own authors and licenses.

*Not affiliated with 2K Games, Illusion Softworks or Hangar 13. Mafia is a trademark of its respective owners. No game files are included.*
