# Changelog

Development history of the Mafia (2002) co-op mod, build by build. Each "probe" version below was built, run in two game copies side by side and checked against its logs.

Dates come from the development log and from the file dates of the backups.

---

## 0.594 – 0.601: server exe (dropped), race buffer, gunshot sounds (2026-11-28, backups 0.593, 0.595)
- **0.594 – 0.595** coop-server.exe (own UDP relay, SA:COOP's way, mod/server.c): host runs it hidden, relays host <-> one client; lobby fixes (single net_init, server answer from both threads). **Dropped by the owner** (no exe in the mod: antivirus; 0.593 felt a bit better in a 120 km test, ~30-35 ms, 0 % loss). Kept in mod/backup_0.595.
- **0.596** (from 0.593) role_commit fix kept; **race cars (RCM1) buffered** on the host clock with the adaptive delay, applied every frame.
- **0.597** AITUNE: mise07-sara alley enemies x1.6 instead of x2.
- **0.598 – 0.599** **Gunshots heard on the other side:** SHT1 both ways for every shot, the receiver plays the weapon's 3D sound (predmety.def sound, one-off like the pick-up sound); shots > 300 ms late not played. Host enemy noise for the client's shots unchanged.
- **0.600** Race scene, client: FOV forced to 70 deg every 2 s outside cutscenes (stayed 40 after a host death / F3).
- **0.601** F9 (to Salieri's bar) off. Release package renamed install/ -> mafia-coop/, now with the recommended Mafia Widescreen Fix (FPS limit 110, draw distance 1200).

## 0.587 – 0.593: buffers, redundancy, ping / loss, link loss (2026-11-27, backups 0.586, 0.587, 0.589, 0.591)
- **0.587** Buffers from 0.586 measured against 0.574 (rider, clumsy lag): move jerk 0.66 -> 0.31 cm, big steps 2.3 -> 1.3 %, jumps at loads 21.6 -> 0.6 cm.
- **0.588** Cubic Hermite places (peer car, police) and Catmull-Rom NPC roots: worse (sample speeds don't match the motion) -> reverted to 0.587.
- **0.589 – 0.590** Peer car frame written to the buffered pose when no car is within 12 m; 0.590 slides between physics and buffer over 0.3 s. Cancelled by the owner -> back on 0.587 (0.589 kept in backup_0.589).
- **0.591** **Puppet buffered:** pkt_pos / pkt_bones carry the sender time; 8 places / turns and 8 bone sets, adaptive delays, shown between two real samples (lerp + <= 150 ms extrapolation).
- **0.592** **Packet redundancy** (pkt_car / pkt_rbc / pkt_act / pkt_pos carry the sample before; bones not repeated). **Ping / loss** (PNG1 10x/s from the lobby thread). **Link loss** after 10 s silence in a game (packets dropped, peer cleared, message). Crash log keeps all lines while a report is written; release log capped at 2 MB.
- **0.593** Ping / loss at the bottom right ("123 ms   loss 4%", green when good).
- install/scripts/coop_probe.asi = 0.593.

## 0.550 – 0.586: online play, network smoothing, taxi skip (2026-11-26 – 2026-11-27, backups 0.549 – 0.585)
- **Owner's result:** online play over the internet works; small momentary sync glitches depending on the connection.
- **0.550 – 0.553** Traffic: client copy replaced when the host slot gets another car (old damage stayed); state record check; client traffic copies take no damage from their own physics; **traffic jitter buffer** (10 snapshots per slot on the host clock, shown 100 ms back).
- **0.554 – 0.556** Peer-car smoothing tries (lerp, buffer while riding) reverted; VELDIAG: car+0x2000 world speed, +0x490 turn speed, +0x60C |speed|.
- **0.557 – 0.563** **Peer car, SA:COOP style:** pkt_car + vel / ang; receiver drives the copy by speed (target from a 10-sample buffer 100 ms back, speed = vel + 4 x error, yaw-only correction); full state 4x/s, loaded at most 1x/s while moving; RIDE crash-damage guard.
- **0.564 – 0.565** LOADJERK / LOADDIFF: ~1.5 m jump after each full-state load; car_state_load keeps car+0x200..0x4A0 and +0xD80..0xDE0 across the load (pit gone on straights).
- **0.566 – 0.570** Steering: KEYDIAG found the controls (steer input +0x694, angle +0x698, gas +0x414 / +0x42C / +0x5B0, brake +0x43C, handbrake +0x428); pkt_car ctl[7] written to the copy before and after its Update. Client: car impact hits (type 8) refused, forwarded non-car hits count as shots.
- **0.571 – 0.574** SPIKE / NETCAR diagnostics (clumsy lag test); no per-frame rotation write, yaw-only turn-speed correction (12 x dy, cap 4 rad/s): *~80 % better (owner)*; 0.573 (sim rotation restore) reverted.
- **0.575 – 0.580** **Taxi /skip1../skip5** (host chat): host + taxi put at fixed spots near each drop-off (CIL1..CIL5); F10 in cars in the taxi mission; taxi end with the client driving its own car; mise02-ulicka keeps the enemies' own aim; every cutscene 10 s no-skip.
- **0.581 – 0.582** Police cars (RBC) on the peer-car pipeline: host sends every 33 ms with speed / turn / controls; client places them every tick from rcb buffers 8..31.
- **0.583 – 0.585** Team-down Retry made two epochs (double load) fixed; "Mission failed" menu of the mission update (fall in mise08-kostel) handled like a death; Retry epoch on a > 3 m jump.
- **0.586** NPC stream (ACT) buffered: 6 snapshots per NPC on the sender clock, shown 100 ms back.
- **install/** (was kurulum/): release package updated to 0.586; Patcher recommendation removed.

## 0.514 – 0.549: all missions fixed, release cleanup, UPnP (2026-11-26, backups 0.533, 0.541, 0.545)
- **Owner's result:** all missions tested and fixed. Next: internet test with a second PC, then release.
- **0.514 – 0.516** Motel intro lock armed by its file "record04d.rep" (*confirmed*); **mission timer HUD sync** (TMR1: HUD +0x40A4 bit 8, time block +0x4158..+0x4170).
- **0.517** mise05 "chevrolet_cp": a copy of Lucas' chevrolet behind the race car after Bob's last dialogue (ACTOR_DUPLICATE steps).
- **0.518 – 0.522** Race camera after a Retry: client FOV 40 deg instead of 70 after the start cutscene; FOV1 sends the host's FOV (0x604890). *Confirmed fixed.* Race start note (Skip race, host only); client race energy 100.
- **0.523 – 0.525** mise11-vila "arrow" (CAR_ENABLEUS, CEU1) and vault cutscene after Retry; "Kasar2" always streamed; mise12-garage opening 10 s no-skip.
- **0.526 – 0.531** Dead-in-car NPCs (crash 0x573154); GatesMan animation step-over tried and taken back; HURTME / HOSTILE diagnostics; client holstered after every load (HUMAN_HOLSTER); client deaths in the first 12 s of a host scene no longer dropped.
- **0.532 – 0.535** ALARMDIAG: mise14-parnik alarm on the client caused by AITUNE on passive humans (beh 0x8); tests 0.459 / 0.533 / 0.534 (AITUNE off) proved it. AITUNE for passive humans now only in mise17-vezeni.
- **0.536 – 0.541** Follow-only cutscene scripts (det trezor, load posledni cast / 2): host starts once the client is back; record15g after F3: client out of its car, gate freeze while the host waits, early effects (ip 133..162) kept and run.
- **0.542 – 0.545** Enemy live shooting x1.10 -> **x1.20** (HUMAN_SETPROPERTY formula); plane engine max fixed at 500 (no compounding on F3).
- **0.546 – 0.547** **Release cleanup:** basic log lines only; windowed=0 default (game's own display settings); release coop.ini = name, join_ip, lobby_port; window thread always runs (full-screen focus fix).
- **0.548 – 0.549** **UPnP:** host page "Auto port (UPnP)" (coop.ini upnp=): SSDP M-SEARCH, AddPortMapping, external IP shown ("Opened - IP: x.x.x.x"), short error texts (no router / no public IP / port taken, …). ws2_32: connect, send, recv, getsockname.
- **kurulum/** release package: dinput8.dll (Ultimate ASI Loader, ThirteenAG, MIT), scripts/coop_probe.asi + coop.ini, DO_NOT_SKIP.txt (install steps, recommended Patcher and Widescreen Fix with FPS limit 120, UPnP / CGNAT help).

## 0.490 – 0.513: missions 19 – 20, gun shop, drawbridges, galery, energy carry (2026-11-23 – 2026-11-25)
- **Owner's result:** every mission tested and playable together; small loading bugs left in 3 – 5 missions. Internet (other PCs, open port) not tested yet: all tests on one PC. Pedestrians, enemies and trams fully synced; foot police only partly.
- **0.490 – 0.491** Client crash 0x573154 after F9 (dead guard with car 0); trams: all 31 in mise19-mesto sent in turns (was the first 24 only).
- **0.492 – 0.493** Gun shop (GUNSHOP_MENU op 98 + push / clear / pop) handled; client's own autosave (0x81 / 0x82) only near the host and on foot (ASAVE); Lucas dialogue push / clear no longer empties the client after a Retry.
- **0.494 – 0.495** DLGTP off after a scene change straight out of a dialogue; client camera / controls stuck after F3 in mise20-mesto.
- **0.496** Garage-full menu auto pick (stack vectors); AITUNE energy x1.4 in the last mission's scenes (mise20_on).
- **0.497** Drawbridges (actor type 20, "sklapx01" / "LLsklap01") synced from the host.
- **0.498** AITUNE energy no longer compounded on every Retry / F3 (autosave holds the raised values).
- **0.499 – 0.507** mise20-galery: enemies "coming back" after a skip (CSLATE and cached hits tried, reverted); first cutscene not skippable for 8 s on both; ammo top-up at the start (revolver spare 36); skip vote held during the own window; temporary god mode tried and removed.
- **0.508 – 0.509** Client: no AIC load in the first 2 s of a scene / after a restart (LS3DF render crash 0x1002A5DE entering mise04-krajina).
- **0.510 – 0.511** SEATPLAN decision 1.75 s; PCD dropped while the host is in that car and in the first 5 s; PCDOUT target = the car place before the load (mise16 fall into the void).
- **0.512** The mission-change save took the client's kept snapshot (energy 150) instead of its real Tommy: kept snapshot dropped when the host's CMN arrives.
- **0.513** Motel intro (mise04-motorest first cutscene) not skippable for 10 s (per-scene lock length).

## 0.458 – 0.489: prison, AI tuning, enemy energy, truck crates (2026-11-21 – 2026-11-23)
- **0.458** mise17-vezeni sewer drop: both kept alive 15 s (GOD); the sewer exit's CHANGE_MISSION not held. (Built in the GitHub-mirror session; .def files completed.)
- **0.459** Client empty after the sewer -> mise17-mesto (held POP vs own push / clear).
- **0.460 – 0.461** **Enemies hear the client's shots:** SHT1 from the client, host adds a noise entry (0x55FA50, type 2) with the host's Tommy as maker.
- **0.462 – 0.467** **AITUNE** (host, every scene but mise11-vila): reactions / sight / hearing / shooting = 1.0 for type-27 enemies (beh 0x10 / 0x8); strength tests (no effect) removed.
- **0.468 – 0.475** **Enemy energy** raised (tests x1.5, x4, x2.75, x2.5 -> **x2.0**), props +0x604..+0x614 and live +0x644..+0x654, once per actor per scene, guarded at 250. Client energy carried across mission changes and F3 (ENCARRY: HUMAN_SETPROPERTY override 300 ms later).
- **0.476 – 0.477** Prison gate after Politik; Lucas' car side jobs count the client driving.
- **0.478 – 0.479** GARAGE_SHOW / garage-full menu handled; mise18-saliery hearse hidden on the client.
- **0.480 – 0.487** **Truck crates** (mise18-mesto "fuckingbox", mise18-pristav "bedna*"): BOX1 take / release both ways, BXS1 state every 2 s; host crashes 0x5C3B48 / 0x589930 / 0x5C38C6 fixed; client stuck dark entering the harbour fixed.
- **0.488 – 0.489** AITUNE off in mise18-pristav; harbour -> city change with the client riding in the host's truck.

## 0.439 – 0.457: checkpoint car, mise16 (Morello chase, both endings), mise17 Lucas (2026-11-20 – 2026-11-21)
- **0.439 – 0.443** **Checkpoint car rebuilt:** after the 0.402 eject at a mission change the client's own car (model kept in the .cc, mode 3) is built again in the next scene, after a Retry / F3 and after a menu load: 5 m behind the host (6.5 m if the host drives), with the client's own heading; signed timer compare (gave up at once before).
- **0.444 / 0.449 / 0.455** mise16-krajina Morello escape route forced for testing (M16_ROUTE 1 bridge, 2 airport); back to the game's own roll (0) after both endings were tested.
- **0.445** mise16-mesto -> krajina: the client is seated in the host's car before the change (it fell through the world on foot); krajina_seat_tick after loads / Retry.
- **0.446 – 0.448** CARNEAR measurement; bridge cutscene death (car crash damage on the client during record16c) refused until 3 s after the cutscene; passenger re-seat after a mission change load (standing in the car).
- **0.450 – 0.454** **Airplane damage sync** (mise16-letiste, APD1 both ways, min of both per engine); plane health x2 (APD_MULT 2, x4 and x1.5 tried); host crash going to the main menu (kept plane pointer) fixed.
- **0.456** mise17-mesto Lucas dialogue: client camera released ("human_looktoactor 1" form + 0x57A560 at DIALOG_END).
- **0.457** Client police no longer spawns foot cops every 330 ms while wanted; standing trams re-sent once a second; Lucas inventory push / clear / pop replayed (deferred POP timer signed).

## 0.406 – 0.438: missions 13 – 15, inventory / save sync, police sync (2026-11-20)
- **Owner's result:** the story plays together from the start up to "Crème de la Crème"; only a few small issues are left in the earlier missions. Save system fully reworked today: the client's weapons and health are saved and stay in sync.
- **0.406 – 0.410** CLSAVE restart bug (Thompson lost across mise13-mesto2 -> zradce) and take-over across a mission change fixed; cop cars sent every 50 ms (was 200 ms, 5 fps look); mise14-mesto sailor disguise (HUMAN_CHANGEMODEL sent) and guard search camera; mise14-parnik fade hold.
- **0.411 – 0.416** GARAGE_CARMANAGER skipped on the client; stale previous-scene puppet in a car parked; stale peer car state; mise15-saliery Vincenzo's bomb (BMB1, client pickup held at its lock).
- **0.417 – 0.426** mise15-mesto: Retry autosave 370, seating at "g_car_0", Sergio chase ("hudcou2") seating, host crash on a menu load with > 512 actors, cc_park of old coop cars, F10 in a car at the port checkpoint; mise15-pristav teleport and truck bed after the load.
- **0.427 – 0.434** INV measurement; **inventory push / pop sync** across mission changes (church -> city keeps the client's weapons); SETMISSIONNUMBER replayed; .cl chain after a menu load; F3 no longer empties the client's inventory (own autosave order); roadblock cop crash 0x57AF9F swept.
- **0.435 – 0.438** **Police sync:** no "army" of extra roadblock cops (one pool per host roadblock); PSE1 seats pool cops in the host's police cars; corepoli_* traffic police cars streamed; orphan police cars hidden; cars keyed by host pointer (the game renames road_bl_C_* -> corepoli_* when cops get back in: no more clone cars).

## 0.371 – 0.405: missions 11 – 13, client car saves, 5 fps fix (2026-11-19)
- **0.371 – 0.374** SEATPLAN only when the scene began with me seated; roadblock call resent every 5 s; pending client-car request dropped at CHANGE_MISSION (mise11-vila end); friend NPCs held at the last host position when not streamed.
- **0.375** **Exit crash** (LS3DF+0x5AC2E in the game's shutdown, ~half of all exits) handled; mise12-garage barricade cars (PCD), garage hint (GHINT).
- **0.376 – 0.380** Garage hint in the HUD lines; CSZONE text / area tests with the camera (AREAFIX); empty CLSAVE snapshots keep current weapons; fordtFor2 at the garage; garage exit circle 60 m; checkpoint text behind script fades.
- **0.381 – 0.389** **CLCAR:** the client's car kept with each save (.cc next to the .cl); RETRYCC faster; client crash 0x47C092 in the road-path search during the truck chase; host crash after F3 in car_tick; Paulie seated in the truck (mesto_paulie_tick).
- **0.390 – 0.394** **5 fps after several Retries:** the client's truck "ForApic" collected thousands of crate children per Retry; fixed. Sam / Paulie / warehouse crash link fixed (*confirmed by the owner*).
- **0.395 – 0.401** mise13-mesto client car (M13CC) after the start cutscene; seated friends' HUD health; **traffic at the restaurant** (own spawn blocked: *confirmed*); carry_onfoot_tick; no coop_car inside the restaurant.
- **0.402 – 0.405** Checkpoint eject at mission changes; mise13-zradce client teleport, the traitor's window jump animation skipped on the client.

## 0.346 – 0.370: missions 8 – 10, client saves (CLSAVE), crash fixes (2026-11-18)
- **Owner's result:** the story plays together from the start up to "Visiting Rich People". Fixes continue.
- **0.346 – 0.348** CSFOLLOW takes a passenger out first; chase-car glass / deform only on growth; mise08-mesto: no coop car (both start in "chev"); freed car slots dropped before reading.
- **0.349 – 0.351** First-aid box effects not replayed; NPC holstered weapon fixed; greyed main-menu lines hidden in the lobby; player fire event (MFE1) forwarded; **trams** (TRM1, Railway actors) streamed; pool police car placement updates the simulation.
- **0.352 – 0.355** mise09-prejimka "Samy" checkpoint (wounded Sam in the barn); AIC streams trucks; mise09-krajina Thompson ammo kept at 50 on both; client crash at the end of mise09-krajina fixed.
- **0.356 – 0.363** **CLSAVE (CLS1):** the client's own Tommy (inventory, energy) stored with each host save as a .cl file and sent back on menu load; truck-bed fix (BEDFIX); door re-registration crash and SEATPLAN packet size (plan never reached the client since 0.338) fixed; inventory no-pause tried and reverted.
- **0.364 – 0.365** Client crashes 0x57AF9F (NPC freed from a seat but left in the in-car state) fixed; NPC deaths that did not take on the client finished by an enemy hit.
- **0.366 – 0.369** mise10-letiste (airport, Frank): CSZONE with the host's controls taken; client's own CAMERA_LOCK stepped over during replayed cutscenes; camera restored after cutscenes; cutscene pre-hold 25 m (8 m for "Animace 10.5").
- **0.370** mise10-mesto "steal detector" (Thor side job) counts the client driving the car; HUD health refreshed after the CLSAVE take-over.

## 0.321 – 0.345: race fail, race HUD, F6 help, chat, Sarah, hooligans (2026-11-17)
- **0.321 – 0.323** Stale proxies' spheres off after a race Retry; client death in the race seen by the host (race fail -> team-down + Retry); **race panel** (time / lap / position) sent to the client (RHD1).
- **0.324** **F6 co-op help** through the game's F1 text path (text table hook for custom ids).
- **0.325 – 0.327** **Chat (CHT1):** T opens, Enter sends, keys polled in tick (ToAscii), game input blanked while open, left-aligned lines.
- **0.328 – 0.333** mise06/07: bar compass frames, fade hold at the bar only in mise06-oslava, Sara camera / control release; up to 8 pedestrian managers and 64 slots each (city centre "manhatan people"); cutscene pre-hold until the client is within 15 m; double cutscene and executor re-run hangs (+0x64 cleared) fixed.
- **0.334 – 0.337** Mission autosaves (0x81 / 0x82) replayed on the client; dialogue camera lock kept until DIALOG_END (signed timeout) + DLGTP; PCDOUT; client's own save folder "savecocl" (host crash on F3 loading the client's file on one PC).
- **0.338** **Seat plan** after loads / Retry (SPL1, coopseat.txt): the driver at a CHANGE_MISSION drives again.
- **0.339 – 0.341** Holds inside command blocks clear +0x64; all wait / vote texts moved to the game's HUD console, and to the top black bar during cutscenes.
- **0.342** **Client deaths outside the race never reached the host:** PCD and DEAD packets shared the magic "MCD1"; PCD is "CPD1" now; death resent every 3 s while dark.
- **0.343 – 0.345** Cutscene pre-hold before the fade (up to 40 ops); CSZONE: both within 10 m passes in every zone mode; doors the peer opened unlocked here; EFX owner fallback scans embedded scripts; DLGTP also on CAMERA_LOCK.

## 0.296 – 0.320: race mission (mise06-autodrom) (2026-11-16)
- **Owner's result:** the story plays together up to the race mission. In the race only the host's race counts (the host must finish first); the client drives the track freely with the AI cars, without times.
- **0.296 – 0.298** Race run (0x549E20, hook at 0x5A6CB1) logged; Skip race (pause result 0x23) counted as won; client death during the race ends it as failed (race-frame hook 0x5497E4); puppet unlinked before the race (host crash on the freed parent frame). Client's own RACING_MISSION6_START (0xA8) held.
- **0.299 – 0.304** Several ways to move the client on after the host's win (0xA8 release with result 1, quick race ended on its first frame with unseen menus, own CHANGE_MISSION): the client's load still hung.
- **0.305 – 0.310** SAMPLE / WAITDIAG diagnostics; racing cars no longer damage the proxy; host doesn't wait for the client at the race exit and the oslava fade; replayed CHANGE_MISSION passes the 0x46E953 wait; CMN1 sends every CHANGE_MISSION target (direct change fallback).
- **0.311** **Cause of the "Please wait" hang:** the mission teardown runs GameDoneStart synchronously and the client's gate held its op -> endless loop. The gate never holds ownerless scripts (script+0x44 == 0).
- **0.312** Race "damage and difficulty" dialog never shown (game defaults: Easy, damage on).
- **0.313 – 0.315** RCM1: the host streams the AI race cars (from the race module list racer+0x238), the client interpolates them. *Race cars move on the client.*
- **0.316 – 0.317** F3 in the race: ends it like Skip race and runs the normal Retry. Client loaded into the host's race car after Retry: put out (RACECAR); race-car slots dropped on epoch / reload.
- **0.318** Race pause menu keeps the world running (DL patch at 0x54973E).
- **0.319** Client race car "coopr_car" built beside the host's race car (RCC1), client seated in it.
- **0.320** Client crash after a race Retry (host streamed freed fmv* cutscene actors): fmv* not streamed; NPC cache revalidated against the actor list.

## 0.270 – 0.295: Clark motel, rescue Sam, dogs, second session, race car delivery (2026-11-16)
- **0.270 – 0.271** Action-menu no-pause tried again on other call sites: the Pick up / Use menu needs the modal call (froze) -> reverted. **Dogs** (actor type 21, own class): host streams them (MDG1), client damage sent to the host (MDH1); collision boxes updated. No friendly fire from the host's shots at the proxy.
- **0.272 – 0.283** Clark motel FordA parked at the pump after any early cutscene end (both sides); parked mission cars a player drove streamed by save (PCD). Rescue Sam: only the host's arrival counts, the host's lock is stepped over while > 6 m away, checkpoint = the script's frame with a 12 m circle, hint text on both (general host auto-move removed at the owner's request). Wall first-aid boxes ("lekarn*") run locally on the client.
- **0.282 – 0.284** Second session in the same game: save receiver, lobby flags, car / NPC / dog caches and epoch state reset when back in the main menu.
- **0.285 – 0.289** No client late-join skip for 60 s after a CHANGE_MISSION; SEATFIX skipped when the client drives; duplicate "Front" entry removed (b+0xEC); F10 during a checkpoint wait: on foot, 1.5 m from the other player.
- **0.290 – 0.295** One-seat race car: the client is put out (ONESEAT); stale seat occupants freed (ENTRY2). Race car delivery to Bob: host's lock / dialogue held during the checkpoint wait, client placed next to the host (BOBTP). Effects of unregistered scripts found by owner name (bar back door CHANGE_MISSION reached the client).

## 0.253 – 0.269: taxi mission, Molotov Party, car doors (2026-11-15)
- **0.253** *Confirmed: mission 2 (mise02a-taxi) reached safely on both; probe_0.252 = known-good base.* F10 (client): teleport to the host, 9 m behind its direction of travel, with the car.
- **0.254** Car streams paused too long after a CHANGE_MISSION chain (pause now ends on a new epoch, 30 s). F10 on the host too. *Confirmed: cars visible at the Molotov Party start.*
- **0.255** Skip votes carry the cutscene id (a vote from the previous cutscene no longer skips the next). *Confirmed: Molotov Party opening cutscenes in sync.*
- **0.256** No ride re-seat while a coop-car build for that car is pending.
- **0.257 – 0.258** Host could not enter the client's coop car (no door points): doors allowed and re-registered for cars the peer drives (F11 experiment removed).
- **0.259 – 0.261** Host can open the client's car seats when standing at it; companions (Paulie) moved out of the coop car on both sides; NPC spheres inside a peer-driven car sunk.
- **0.262 – 0.263** Door points re-registered every 500 ms on cars the peer drives; F3 refused inside the client's car (crash); Paulie mover extended; DLL-detach return addresses logged.
- **0.264** Molotov Party: no coop car (both start in "auto"; the client rides).
- **0.265** Parked mission cars "enemycar*" (Morello's garage) synced by save hash (MCD1); client hits on them sent; car Hit hooked.
- **0.266** Detector counts host + proxy as one (Morello's bar trigger never fired with both players near). Broken glass not re-broken by loads.
- **0.267** GARAGE_ENABLESTEAL (Ralph's lessons) replayed on the client.
- **0.268** Action-menu no-pause patch tried and reverted at the owner's request. SEATFIX after a loaded save (nobody at the wheel). Host crash at F3 after leaving a traffic car fixed.
- **0.269** Doors / seats of the car I got out of restored (could not get back in after a loaded save).

## 0.219 – 0.252: checkpoints, enemies, F3 Retry, first missions (2026-11-15)
- **0.219 – 0.222** Mid-mission hold moved to the script fade (ZATMYSE to black); NPC death attacker fixed (client counted friendly kills); client freeze after a skipped replayed cutscene (effects dropped while the gate was open) fixed.
- **0.223 – 0.227** Enemy hit spheres follow NPCs brought in later; HUMAN_ADD/DEL/ACTIVATEWEAPON replayed; NPCs leaving cars on the host leave them on the client; NPC hand weapon synced; ground weapons in the right sector (visible indoors); corpses no longer solid.
- **0.228 – 0.236** **Client-first checkpoints:** DETECTOR_INRANGE count fix (DETFIX), detector frame boxes woken for the client, ISPOINTINAREA area fix for the parking-lot checkpoint; checkpoint hold zone = that area ("Both players must be at the checkpoint").
- **0.237 – 0.240** F3: host Retry key. 60 km/h limit found (car +0x1560), change dropped at the owner's request.
- **0.241 – 0.243** Client crashes after F3 (roadblock during restart, seat freeing too early) fixed; client's own ENDOFMISSION held during restarts.
- **0.244 – 0.246** Cutscene id (FNV hash) in the cs packet: hold counts only the same cutscene. F9: teleport to Salieri's bar. Intro ENDOFMISSION(passed) no longer held.
- **0.247 – 0.251** Intro video (PLAY_AVI_INTRO) skipped in co-op. Client follows replayed cutscenes (pad = gating or replay hold); CSFOLLOW brings the client to the host after a cutscene moved it. CCGUARD around the city-caching walk.
- **0.252** Client crash after the mission 1 -> 2 load (stale car pointers across CHANGE_MISSION): car streams paused until the new scene.

## 0.214 – 0.218: co-op HUD, co-op saves, mid-mission cutscene wait (2026-11-14)
- **0.214** Co-op HUD hook after the game HUD (0x5BD8E8 -> hud_draw): lobby name over the other player's head (camera projection, font 3); health number in pkt_cs.pad3; friend-box calibration; TAB map arrow + name (map uv formula), pinned to the map edge.
- **0.215 – 0.216** Friend box off; health 0-100 under the name (green >= 75, yellow >= 30, red), hidden after 3 s without a packet. Tag range 150 m.
- **0.217** Co-op saves in `savecoop\` (the three save path strings switched in a Host/Join role, restored on leaving the lobby; profiles copied once; host saves received by the client go there too). kernel32: CreateDirectoryA, CopyFileA; kernel32.lib rebuilt with `dlltool -k`.
- **0.218** Client dropped all host effects at the taxi mission (it loads first on a mission change): stale rule now host start > client start + 20 s. Host holds a mid-mission RECLOAD / RECLOADFULL until the client is within 10 m ("Both players must be here").

## 0.207 – 0.213: dialogues, Retry in own cars, traffic slot (2026-11-14)
- **0.207** NPC dialogue subtitles on the client: ENTITY_TALK / ENTITY_TEXT (enemy ops), HUMAN_TALK, HUMAN_STOPTALK, SUBTITLE sent by the host and replayed in the client's script copy. On DIALOG_BEGIN the client is moved 1.2 m beside the host and its controls are locked until DIALOG_END.
- **0.208** Client crash at the start of a conversation fixed (teleport called as ACTOR_SETPOS does: stdcall on 0x5D92D0(game)). *Confirmed: conversations and subtitles work.*
- **0.209 – 0.212** Retry after the city load: the client's garage car copy named "coopc_N" on the host and followed by hash; copies from a save adopted; fixed Retry spot after the bar's garage; host moved back into its own last car; client retakes the wheel of its own car; signed time check. *Confirmed: Retries keep each player in its own car.*
- **0.213** Client traffic: the manager's last slot never spawned (0x4AB910 free-slot checks); both checks skipped for the mirror's own call.

## 0.201 – 0.206: garage exit, ESC without pause (2026-11-14)
- **0.201** Client reseated at the wheel after the load (car facing fixed).
- **0.202 – 0.204** LOADDO diagnostic decoded the garage exit script (DETECTOR_INRANGE, nearest actor within 5 m, CHANGE_MISSION); loaddo crash fixed. Retry rebuild of the client's car (8 m in front, autosave "coop_car" reused). Client game-over menu never shown: dark "Waiting for host..." until the host's Retry. *0.204: both players in one car pass the garage exit.*
- **0.205 – 0.206** ESC menu keeps the world running (menu call site 0x5BE975 `xor dl,dl` -> `mov dl,1`; Game.exe encodes it 32 D2). *Confirmed.*

## 0.196 – 0.200: scene changes together, cops, exit (2026-11-14)
- **0.196** Client "Exit game" hang: script holds off for 60 s after the in-game menu returns "leave" (speculative). STALL diagnostic and lobby-thread log flush.
- **0.197** Client crash after the garage -> city load fixed (NPC / driver / traffic / door caches dropped on every scene change). **Scene exit together:** the host holds CHANGE_MISSION until both players are close; "Both players must be at the exit" message. Car carry-over through the load (MCZ1: on foot / riding / driving + model).
- **0.198** Exit zone 10 m. The car the game re-creates after the load (only on the driver's side) is built on the other side too, by name and model.
- **0.199 – 0.200** Frozen old puppet in the air after a scene change: the old puppet frame is parked under the map (current parent tracked on each relink).

## 0.188 – 0.195: Load Game together, cops (2026-11-14)
- **0.188 – 0.189** Experiments against walking through mirrored traffic cars on the client (rest logic, mission+0xEC). No effect / worse: reverted to 0.187.
- **0.190** **Load Game together:** the host sends its save file to the client (MSV1 chunks with crc, MSV2 resend), the client writes it and loads the same save. *Tested OK (Molotov Party).*
- **0.191** Host crash on Retry (state load into a freed coop car) fixed; all car references dropped on Retry / restart.
- **0.192** Companions that climbed into the host's copy of the client's car are moved back into the host's car. COPDIAG.
- **0.193** Client crash in car scans (scan past the car struct end) fixed.
- **0.194** Client bullets passed through police pool cops (no hit spheres on the client): spheres made for streamed NPCs that have none.
- **0.195** Cops killed by the client fall on both sides (dead NPCs keep following the host's frames). *Accepted.*

## 0.177 – 0.187: Retry fixes, client's own car, chase car (2026-11-14, backup 0.187)
- **0.177** Client hang after Retry fixed: "host plays" also needs no black fade (0x8000) and no recent cutscene; any cutscene releases the gate; the client's own cutscene ops wait while a replayed one plays.
- **0.178** Host death without ENDOFMISSION restarts the client with the host's next start. Driver choice after Retry fixed. Roadblock replay after Retry delayed / skipped (client hang at the 2nd Retry).
- **0.179 – 0.181** Stale world packets dropped during restarts. "Tommy clones" after Retry (old puppet / proxy actor left in the world) parked under the map and frozen.
- **0.182 – 0.183** **Client's own mission car:** when a script seats the player in the mission car, each side builds a copy of it ("coop_car") 3.6 m to the left and the client drives it. *Tested OK (taxi).*
- **0.184 – 0.186** **Chase car sync:** AI-driven mission cars streamed from the host (MAC1). Client crash in car_recv on a freed car fixed.
- **0.187** Coop car built 0.7 m higher (fell through the road). *Known good: own taxi, chase car sync.*

## 0.174 – 0.176: crash report, HUD and mission start fixes (2026-11-14)
- **0.174** Crash reporter (vectored exception handler: code, address, registers, stack code addresses). HUD flag word logging. Opcode names for music, subtitles, autosave etc.
- **0.175** Mission start in a car: the host drives if the mission put both players in the car. Client crash at the end-of-mission cutscene fixed (a replayed cutscene no longer releases the client's script gate). Client HUD follows the host's HUD state (packet "HUD1"): HUD comes back after Retry.
- **0.176** Client script gate waits until the host has been in game for 3 s, so the client reaches its own opening cutscene at the taxi mission start.
- Open: the mission's chase car is not synced.

## 0.155 – 0.173: cutscenes together, lobby, New Game together (2026-11-13 – 2026-11-14)
- **0.155 – 0.157** Cutscenes start on both sides together (RECLOAD / RECLOADFULL held until the other side is ready, 60 s host timeout). Window messages pumped while waiting ("not responding" fixed). Cutscene packet length fixed.
- **0.158** First lobby (separate window, "Host ol" / "Katil").
- **0.159 – 0.160** Main menu reverse engineered (menu items, .mnu records, vtables). Cutscene packet magic clash fixed (MCS1 -> MCU1).
- **0.161** **Lobby inside the game's own main menu:** Host Game (name, port, Create server) / Join Game (name, host IP, port, Join). Host binds 0.0.0.0:<port>, client sends to IP:port; settings saved to coop.ini. Cutscene skip only when both press skip (SA:COOP style), with "Waiting for the other player to skip..." overlay. Frame hook so the socket is read during cutscenes.
- **0.162 – 0.168** Lobby drawing and layout fixed (one "Host/Join Game" line under Quit, pages reuse the menu's own lines). Typing names / IP / port works (GetAsyncKeyState). Load Game from the host lobby (client needs the same save). "No server found" after 5 s; Back from a lobby closes the socket.
- **0.166 – 0.168** *Tested end to end:* host New Game from the lobby, client follows, intro cutscene skipped only when both pressed.
- **0.169 – 0.171** Host crash at the first mission (taxi) fixed: a new scene rebuilds the puppet and proxy. Client hang in the intro fixed (script gate no longer freezes during a cutscene). Skip vote timing.
- **0.172 – 0.173** Cutscene opcodes never gated (client hang at the taxi mission start fixed). Taxi start: the client rides in the rear seat. Retry at the taxi mission works (host stops waiting for a frozen client). Skip lag removed.

## 0.148 – 0.154: arrest of the client, police HUD, roadblocks after Retry (2026-11-13, backups 0.149, 0.154)
- **0.148** The host's cops arrest the client (arrest action detoured: no host camera freeze, "MAR1" to the client, which plays the arrest on its own player).
- **0.149** No game-over menu on the client after an arrest; it restarts with the host's Retry. Client shows the handcuff icon from the host's police entry ("MWS1"). *Known good.*
- **0.150** Red crime text on the left shown on the client ("MTX1").
- **0.151 – 0.153** Police pool humans named and tracked by pool index; pool cops re-tracked after Retry; host's last roadblock replayed once per mission.
- **0.154** After a Retry the host's cops and police car no longer vanish on the client (roadblock replayed 2 s after the client comes back). *Known good.*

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
