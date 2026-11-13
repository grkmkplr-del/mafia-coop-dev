# Changelog

Development history of the Mafia (2002) co-op mod, build by build. Each "probe" version below was built, run in two game copies side by side and checked against its logs; the full per-version log (what was tried, what the logs showed, what changed) is in [NOTES.md](games/mafia-the-city-of-lost-heaven/NOTES.md).

Dates come from NOTES.md where it gives them, otherwise from the file dates of the known-good backups in `backup/`.

---

## 0.145 – 0.147: police and client crimes (2026-11-13)
- **0.145** The host's police learn about the client's crimes by replaying the game's own "reporter" calls (packet MCX1) instead of copying flags.
- **0.146** Diagnostics: why the host's police do not always react to a replayed client crime.
- **0.147** The police see a weapon drawn by the client (the game's own weapon-drawn check, mirrored for the client's player).

## 0.140 – 0.144: police pool and roadblocks (2026-11-12, backup 0.144)
- **0.140** Second police pool refill on the host handled; unplaced pool cars at 0,0 stay hidden.
- **0.141** Roadblock cars get the host's police model on both sides (each side picked a random one).
- **0.142 – 0.143** Cops renamed by the game on deploy are still tracked under the name they were created with.
- **0.144** Tracking list for roadblock cops raised from 16 to 64 (all cops of a deploy are synced).

## 0.124 – 0.139: arrest and police (2026-11-12, backups 0.129, 0.136)
- **0.124 – 0.128** Arrest detected through the police game-over menu; Retry after an arrest restarts the client after the host.
- **0.126** The client no longer spawns its own chase cars and cops.
- **0.128 – 0.129** Client hits on street pedestrians are sent to the host; client-shot pedestrians die on both sides.
- **0.130 – 0.134** Diagnostics: where police cars and walking cops come from (roadblock and police pool code found).
- **0.135 – 0.136** Police pool cops and roadblock cars mirrored (shown/hidden and placed like the host's). Client sees the host's cops get out; the police car no longer vanishes. *Known good.*
- **0.137 – 0.139** The client's player is registered with the host's police; client crimes raise the police level on the host.

## 0.115 – 0.123: traffic drivers (2026-11-12, backups 0.121 – 0.123)
- **0.115 – 0.117** A driver pulled out of a traffic car by the host appears on the client as the same person, in place, and is streamed.
- **0.118 – 0.121** Driver model sync tried (switched off again in 0.121, code kept).
- **0.122** The client can pull a driver out too: the host sees the same person, in sync; a kill by the client is a kill on the host. *Tested OK.*
- **0.123** The host's hits on a client-owned driver are applied through the client. *Tested OK.*

## 0.106 – 0.114: pedestrians (2026-11-12)
- **0.106 – 0.108** Street pedestrian managers mapped; the host's pedestrians mirrored on the client from the game's own save data.
- **0.109** No more full reloads: walk animations no longer restart, deaths play once.
- **0.110 – 0.112** Same skins on both sides (model file tracked per slot).
- **0.113 – 0.114** Crouching and lying pedestrians stay in the host's state on the client. *Accepted.*

## 0.87 – 0.105: traffic (2026-11-12, backup 0.102)
- **0.87** NPC passengers on the client.
- **0.88 – 0.92** World census; traffic managers found; traffic mirror (`traffic=1`).
- **0.93 – 0.95** Traffic cars and their paint mirrored. *Accepted.*
- **0.96 – 0.101** Picklock, pulling the driver out and driving a traffic car work on the client; traffic car identity by record.
- **0.102** Taking a traffic car leaves no duplicate; either player can ride along in the other's stolen car; Retry after the game's own failure menu works on both. *Known good.*
- **0.103 – 0.105** Mirrored traffic cars are solid for cars (car-vs-car collision). Walk-through for people still open.

## 0.76 – 0.86: passengers (2026-11-11 – 2026-11-12, backup 0.86)
- **0.76 – 0.80** Riding along: who drives is tracked, garage cars synced for the watcher, real passenger seats.
- **0.81 – 0.85** Seat rules fixed (a passenger never takes over driving); the host can drive with the client aboard (the client's hit spheres were blocking the car).
- **0.86** Passengers can get out with the engine running. *Known good for passengers.*

## 0.56 – 0.75: cars (2026-11-10 – 2026-11-11, backup 0.75)
- **0.56 – 0.63** Car ownership and hand-over between players; car lock state found.
- **0.64** Lock sync: picklock once per car, for both players.
- **0.65 – 0.71** The car's simulation moves with the streamed car; stale positions and loose frames carried.
- **0.72 – 0.73** Full car state through the game's own save/load, plus a 15 Hz state stream: shadow follows, the car is solid while driven.
- **0.74 – 0.75** No glass burst on every load; no extra local damage on a stream-fed car. *Known good for cars.*

## 0.41 – 0.55: weapons, world items, doors (2026-11-10)
- **0.41** The other player's weapon model is shown in their hand.
- **0.42 – 0.43** Ground weapons mapped; enemies killed by the client die properly on both sides and can be looted.
- **0.44 – 0.52** Design rule: mission-given weapons stay takeable by both players, run-time drops are single. Run-time ground items synced.
- **0.53** Doors synced; the game's own game-over menu used on the client.
- **0.54 – 0.55** "Waiting for host" overlay during restarts.

## 0.19 – 0.40: combat and mission flow (2026-11-09)
- **0.19** Client hits reach the host.
- **0.20** Friendly NPC health bars on the client.
- **0.21 – 0.25** End of mission and **Retry** on both sides; cutscenes no longer freeze the client.
- **0.26 – 0.28** Hit spheres follow the streamed NPCs: every client bullet hits. *Combat milestone for friendly NPCs done.*
- **0.30 – 0.37** Proxy actor for the client's Tommy on the host: enemies can see, target and damage the client.
- **0.38 – 0.40** Detectors count both players; team wipe and shared game over. *Confirmed by the owner.*

## 0.9 – 0.18: mission sync and NPCs (2026-11-09)
- **0.9 – 0.10** Client mission scripts gated off; host effect log.
- **0.11** Effect replay works: the host's script effects are applied on the client.
- **0.12 – 0.18** Mission NPCs streamed from the host (Free Ride and the car park mission); no jitter, same NPCs in both copies.

## 0.4 – 0.8: puppets (2026-11-09)
- **0.4** UDP position exchange between the two copies.
- **0.5 – 0.6** The other player is visible as a puppet, with rotation and smoothing.
- **0.7 – 0.8** Skeleton mirroring: the puppet plays all animations.

## 0.1 – 0.3: hook point (2026-11-09)
- ASI probe with a build gate (exact bytes checked before any patch), script command logging.
- Per-copy settings in memory and windowed mode, so two copies run side by side.
- Local player position read and logged in both copies. *Milestone M2 met.*

## Research (2026-11-09)
- Game identified (Steam app 40990, LS3D 3.95, `Game.exe` SHA-256 `303eb95e…f298`).
- Static recon with Ghidra: script engine, command dispatcher, opcode ids, command census of all shipped mission scripts.
- Plan and milestones (PLAN.md).
