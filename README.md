# Alien: Isolation co-op

A two-player co-op mod for *Alien: Isolation* (2014). You each run your own copy of the campaign, and the mod keeps
the two games in step: you see your partner (as a story character, if you like), doors, items, story steps, saves
and deaths are shared, and with the experimental mode on there's one alien hunting you both.

| In a level | When you die |
|---|---|
| ![Partner marker and motion tracker](docs/img/level.png) | ![Spectating your partner](docs/img/spectating.png) |

**New to the mod? [How it works](docs/how-it-works.md) explains every part in plain terms, with diagrams.**

## Install and play

You need: Alien: Isolation on **Steam** (the mod is built for the Steam version), your own Steam account each, and
Windows. For character bodies in every level, also the free [.NET 8 runtime](https://dotnet.microsoft.com/download/dotnet/8.0)
("Run desktop apps", x64).

### 1. Download

Get `alien-isolation-coop.zip` from the [latest release](https://github.com/phoenixd123/alien-isolation-coop/releases/latest)
and unzip it anywhere (your Downloads folder is fine). Both players do this.

### 2. Install

Close the game, then double-click **`install.bat`** in the unzipped folder. It asks whether you want character
bodies (say **Y** if you installed .NET 8: your partner then shows up as a story character in every level, and the
alien can see them). That's it.

![The installer](docs/img/install.png)

What it does: finds the game through Steam, checks it's the version the mod is made for, backs up the game's
`steam_api.dll`, copies the mod and `lobby.exe` into the game folder, and copies your saves into
`coop_saves\default` so co-op never touches your normal saves or Steam Cloud. With character bodies it also copies
five characters into the level files, after backing up the originals. `AI.exe` is never changed.

To remove the mod, double-click **`uninstall.bat`**: everything goes back as it was (your co-op saves stay in
`coop_saves`). Steam's "Verify integrity of game files" also puts the game files back.

### 3. Start the lobby

With Steam running, open **`lobby.exe`** in the game folder (Steam → Alien: Isolation → Manage → Browse local
files). Type your name and pick who your partner sees you as.

- **Playing over the internet:** open the **Internet** tab. One of you presses **Host a Steam lobby**; the other
  sees them under *Friends online* as "hosting co-op" and presses **Join**. The host can also invite friends from
  the lobby screen (they accept in Steam with their lobby window open). No IP addresses, no port forwarding.
- **Same network (LAN):** one presses **Host a game**, the other picks it from *Games on your network*.

| Internet tab | Inviting a friend |
|---|---|
| ![Lobby: internet tab](docs/img/lobby_internet.png) | ![Lobby: invite a friend](docs/img/lobby_invite.png) |

### 4. Same save, ready, start

The lobby checks that you both have the same mod, the same game build and the same save. If your saves differ,
the joiner presses **Copy host's save** (their own is backed up first). Then the joiner presses **Ready** and the
host **Start**. Both games open at the same moment, already connected.

| Different saves | Ready to start |
|---|---|
| ![Lobby: copy the host's save](docs/img/lobby_save.png) | ![Lobby: both players ready](docs/img/lobby_ready.png) |

### 5. Play

Both pick **Continue Game**. Your partner shows up as a green marker (and as a character, with bodies on). The
**Experimental mode** box in the lobby turns on character bodies and the one shared alien.

| A cutscene starts in your partner's game | Hold F7 to go to your partner |
|---|---|
| ![Cutscene: joining your partner](docs/img/cutscene.png) | ![Regroup](docs/img/regroup.png) |

**Controls:** hold **F7** to regroup with your partner if you're separated or stuck. Hold **F9** for 2 seconds
while spectating to go back to the checkpoint on your own.

Play windowed or borderless; exclusive fullscreen can hide the overlay.

## What's shared

- **Where you are:** a marker with your partner's name and distance, an arrow when they're off screen, and a
  motion tracker in the corner. With character bodies, your partner walks around your game as the character
  they picked.
- **The world:** doors, unlocked and cut doors, items and pickups (they vanish for the other player), keycards,
  tools, weapons and blueprints (you both get them), every story step, and every saved world state, in every
  level, found automatically from the game's level files.
- **Saves:** when one of you saves (a save terminal, the save before a level exit, a mission checkpoint), the
  other's game saves at the same point, so a death or a quit takes you both back to the same place.
- **Levels:** when one of you takes a lift, tram or exit to another level, the other's game follows.
- **Cutscenes:** when one starts, your partner is moved to you so you watch it together.
- **Lift rides:** a partner standing next to you rides along.
- **Deaths:** when you die you watch through your partner's eyes; when you're both down, both games go back to
  the last save. Humans and androids killed in one game die in the other too.
- **The alien (experimental):** one alien for both. The host's alien hunts, and the joiner's alien walks the
  same path with its own animations, knows what the host's has learned, and when it gets the joiner's body the
  joiner dies.

## Where it's at

Tested on the Steam version (build 4940658), mostly with two copies of the game on one PC driven by a test bot.
Full notes: [docs/testing.md](docs/testing.md). A per-mission check of what the sync covers, from the level files:
`tools/syncmap/audit.py` (every story mission's steps are shared; every level's exit is wired).

| Feature | State |
|---|---|
| Install, uninstall, game boots with the mod, `AI.exe` untouched | works |
| Co-op saves kept apart from your normal saves and Steam Cloud; achievements and stats blocked | works |
| LAN lobby: find, ready, save copy, start | works in game on one PC |
| Steam lobbies, invites, save copy over Steam | written, screens checked; not run with two Steam accounts yet |
| Partner marker, motion tracker, regroup (F7) | works in game |
| Character bodies in every level (`install.bat` → Y) | works in game (airport, Survivor) |
| Doors, pickups, story steps, automatic world sync | works in game for what the bot could reach (airport, the opening, Survivor) |
| Shared alien: path, vents, learning | works in game (Survivor): the two aliens stay within about a metre |
| Partner events held while your level loads | works in game (fixed a crash when joining a level already in play) |
| Shared saves | new, not run in game yet |
| Shared NPC deaths | new, not run in game yet |
| Level changes, cutscene pulls, lift rides together, the alien killing the joiner | written; not seen in game yet (the bot can't play that far) |
| Deaths and spectating | works with real deaths in a level |
| Two PCs | not tried yet |
| Split screen on one PC through [Couchlink](https://github.com/cranebeaker/couchlink) | recipe written, not run inside Couchlink yet |

## Troubleshooting

- **"AI.exe is a different build"**: the mod only supports the Steam version. GOG and Epic builds aren't supported
  yet.
- **Character bodies skipped ("needs the .NET 8 runtime")**: install the .NET 8 runtime (x64) and run
  `install.bat` again.
- **The lobby doesn't see the other game on a LAN**: allow `lobby.exe` and `AI.exe` through Windows Firewall on
  private networks, or type the host's address under *Join by address* (the host's address is on their lobby
  screen). Over the internet, use the Internet tab instead.
- **Your friend's Steam lobby doesn't show up**: you both need Steam running and each other as Steam friends; the
  host has to keep the lobby window open.
- **Something went wrong in game**: the logs are in `coop_logs` in the game folder; please attach them to an issue.
  Starting the game with `AIC_DIAG=1` set also logs crashes and unexpected exits.
- **Copy host's save** replaces the joiner's co-op save; the old one is in `coop_saves\backup\`.

## Known issues

- The partner marker is an overlay, so you can see it through walls.
- Without character bodies, your partner has a body only in levels that already have the character; elsewhere
  they're the marker and tracker blip, and the alien in your game can't see them.
- With the shared alien, its attacks and kill animations only play in the host's game.
- Things that happen over and over (a terminal you can use again, music and light zones) stay with the player who
  did them. Each game's lift doors and cab work on their own.
- Humans and androids think on their own in each game; only their deaths are shared.
- TECH_COMMS doesn't get the extra character bodies (one of its mission scripts can't be read by the level tool);
  the characters it already has still work.
- Only deaths that go through the game's normal death script are caught.
- Spectating updates 20 times a second, so fast turns look a bit stepped.
- UDP mode has no NAT punching; over the internet use the Steam lobby.
- Two copies on one Steam account can't reach each other over Steam, so testing on one PC uses UDP.
- Fullscreen copies minimise when they lose focus. A new profile starts with the brightness screen.

## Without the lobby

`play-coop.bat` in the game folder:

- `play-coop.bat steam-host`: your Steam ID shows in the game window and in `coop_logs\my_steam_id.txt`; send it to
  your friend, who runs `play-coop.bat steam-join <your Steam ID>`.
- `play-coop.bat host` / `play-coop.bat join <host IP>`: direct over UDP 45500.

**Split screen (Couchlink):** add `couchlink\alien-isolation-coop.json` from the zip to Couchlink as a recipe; two
players take a seat and press Play. Seat 0 hosts, seat 1 joins on the same PC; one Steam account is enough.

## Character bodies (skins)

Pick how your friend sees you in the lobby. Your friend's game spawns you as that character. Without character
bodies installed, a level can only show characters it already has, so you may show up as another story character
there.

Every skin, with how many of the 20 levels have it out of the box (the cards are drawn by `tools/skincards`):

| | |
|---|---|
| ![TAYLOR](docs/img/skins/taylor.png) | ![SAMUELS](docs/img/skins/samuels.png) |
| ![AXEL](docs/img/skins/axel.png) | ![RICARDO](docs/img/skins/ricardo.png) |
| ![MARLOW](docs/img/skins/marlow.png) | ![WAIT](docs/img/skins/wait.png) |
| ![VERLAINE](docs/img/skins/verlaine.png) | ![CONNOR](docs/img/skins/connor.png) |
| ![DR_KUHLMAN](docs/img/skins/dr_kuhlman.png) | ![SPACESUIT_HEYST](docs/img/skins/spacesuit_heyst.png) |
| ![SPACESUIT_MEEKS](docs/img/skins/spacesuit_meeks.png) | ![ANDROID](docs/img/skins/android.png) |

Installing character bodies (`install.bat` → Y, or `install.ps1 -Skins`) copies the five main characters (Taylor,
Samuels, Axel, Ricardo, Marlow) into every level with `tools/skinprep`. It keeps each level's model files byte for
byte and adds the new models at the end; each written level is read back and checked before it's installed, and
the originals are backed up to `coop_backup\skins\`. The game checks some of its data files against a built-in
table and quits silently when one has changed; the mod waives that check in memory for the files skinprep changed
(and only those).

## How it works

`steamwrap/` builds a stand-in `steam_api.dll`. It passes every call through to the real one (renamed
`steam_api_real.dll`), points cloud saves at `coop_saves\<profile>\`, swallows achievement and stat writes,
lets two copies run side by side (`AIC_PROFILE`), and loads `coopnet.dll`.

`coopnet/` is the co-op part:

- **Position.** It reads the player camera each frame (`[exe+0x12F0C88]+0x58`, record at `+0x78C`) and sends
  position and rotation 20 times a second, over UDP or Steam P2P (`ISteamNetworking005`, channel 7).
- **World sync.** Cathode runs level scripts as messages ("run method M on entity E"), and every entity has a
  path of IDs from the level files that's the same on both PCs. coopnet hooks `EntityManager::call_method`
  (RVA 0x526680), watches for a handful of messages, and replays them on the other side:

  | You do this | Your partner's game does this |
  |---|---|
  | a `Door_Package` sets `IsOpen` | `request_open` on the same door (locked doors stay locked) |
  | a `Door_Mechanism` sets `IsLocked` false (hack, keycard, code, lever, button) | the same, so the door is unlocked |
  | the `SwitchLevel` script loads another level | the same `SwitchLevel`, so they load that level too |
  | a `Checkpoint` saves the game | the same `Checkpoint`, so their game saves too (while alive, at most every 10 s) |
  | a pickup sets its "collected" value | the load-time "already taken" path, which hides the item |
  | a `LogicOnce` in one of the 35 story mission composites fires | the same `LogicOnce`, and their mission script carries on |
  | **automatic:** a persistent `VariableBool`/`LogicSwitch` is set, or a never-reset `LogicOnce` fires, anywhere in the world | the same, found from `coopnet/syncmap.h` |
  | `SetPlayerHasKeycard` / `SetPlayerHasGatingTool` | the same, so they get the card or tool |
  | (host only) `NPC_WithdrawAlien`, `NPC_AlienConfig`, `NPC_SetAlienDevelopmentStage` | the same on their alien |

  The automatic part comes from the level files: `levelmod syncscan` dumps every level's scripts and
  `tools/syncmap/gen_syncmap.py` picks every entity the game saves and every one-time gate, leaving out composites
  that belong to one player. The result is compiled into coopnet: 135 state entities and 1,259 one-time steps
  across the 20 levels. Events from your partner wait until your own level has been running 8 seconds.
- **Death.** It catches `TriggerDeath` on the player's `Health_Damage_Death` script, holds back the game-over menu
  while you spectate, and renders your partner's view. When both are down both games load the last save.
- **The alien and NPCs** (`coopnet/alien.c`). The joiner's alien skips its behaviour tree and gets the game's
  move-in-direction order towards the host's alien each frame; learning and setup are copied; the vents are
  handled. NPC deaths go both ways by script handle, with the game's own force kill.
- **Partner body** (`skin.c`): a story character spawned the way AI-MP spawns characters, kept where your partner is.

Settings are environment variables: `AIC_COOP_MODE` (`host`, `join`, `steam-host`, `steam-join`),
`AIC_COOP_PEER`, `AIC_COOP_PEER_STEAM`, `AIC_COOP_PORT`, `AIC_COOP_NAME`, `AIC_PROFILE`, `AIC_COUCH_SEAT`,
`AIC_SEED_SAVES`, `AIC_SFX`, `AIC_SYNC`, `AIC_CUTSCENE_TP`, `AIC_SKINS`, `AIC_SKIN`, `AIC_SHARED_ALIEN`,
`AIC_SPECTATE_CAM`, `AIC_HOLD_MENU`, `AIC_DEATH_NOFADE`, `AIC_DIAG` (log crashes and exits). For testing:
`AIC_SPECTATE_TEST=1`, `AIC_LIFE_TEST=<seconds>`, `AIC_DEBUG_SPAWN=<entity>:<instance>`, `AIC_DEBUG_LURE=1`.

## Building

Needs [Zig 0.16.0](https://ziglang.org/download/), and the .NET 8 SDK for `skinprep`.

```powershell
.\build.ps1 -Zig C:\path\to\zig.exe -Dotnet C:\path\to\dotnet.exe
```

That builds both DLLs, `lobby.exe` and `skinprep`, runs the offline tests, renders the overlay and lobby screens to
`build\ui\` and `build\lobby\`, and writes `build\alien-isolation-coop.zip` with `build\SHA256SUMS.txt`.

To try a build without the installer, copy the whole game folder somewhere else first (don't use your real
install). In the copy, rename `steam_api.dll` to `steam_api_real.dll`, drop in `build\steam_api.dll`, add a
`steam_appid.txt` containing `214490`, then start it with `$env:AIC_PROFILE="p1"; .\AI.exe` (and `p2` for a
second copy). Logs go to `coop_logs\`.

## What's next

1. Play the new parts in game: shared saves, NPC deaths, level changes, cutscene pulls, lift rides together, and
   a full mission with two players on two PCs.
2. Steam lobbies with two accounts.
3. Run the recipe inside Couchlink.
4. GOG and Epic builds (their addresses differ).

## Credits

- [OpenCAGE](https://github.com/MattFiler/OpenCAGE) by Matt Filer (MIT): the way coopnet moves the player for
  cutscenes and F7 (`coopnet/engine.c`) follows OpenCAGE's runtime tools, which also confirmed the engine addresses
  the mod uses. The shared alien (`coopnet/alien.c`) uses its "possess a character" method (skipping the behaviour
  tree, the move-in-direction order), its alien learning, setup and sensed-message calls, its spawn call and its
  force kill; the file check that character bodies need waived is the one OpenCAGE's PatchManager patches.
- [CathodeLib](https://github.com/OpenCAGE/CathodeLib) by Matt Filer, used by `levelmod` and `skinprep` to read and
  patch level files. `skinprep` in the zip also ships K4os.Compression.LZ4 and K4os.Hash.xxHash (MIT) and
  xxHash.NET (BSD); their licenses are in `third_party/licenses/`.
- **AI-MP — originally created by Dropper7856** ([github.com/Dropper7856/AIMP](https://github.com/Dropper7856/AIMP)).
  The skin system spawns characters the way AI-MP does: its spawn-request layout and template values and its
  engine addresses (spawn handler, CharacterManager update, teleport, character registry). Used under the AI-MP
  Non-Commercial Attribution License ([third_party/AIMP-LICENSE.txt](third_party/AIMP-LICENSE.txt)), so that
  part of this mod can never be sold. My changes: written in C for this mod, story characters per level instead
  of the Nostromo crew, partner pose from this mod's network packets, teleport-follow only. Me and Dropper7856 have collabed over this.
- Steam interface slot order from the Steamworks headers in the
  [Goldberg emulator](https://gitlab.com/Mr_Goldberg/goldberg_emulator) and its fork
  [gbe_fork](https://github.com/Detanup01/gbe_fork).
- [Couchlink](https://github.com/cranebeaker/couchlink) for split screen on one PC.
- Thanks to the modders whose public notes on the engine (the camera pointer chain and the script call
  layout) gave me a head start.

No game files are included; you need your own copy of the game.

MIT licensed, see [LICENSE](LICENSE), except the AI-MP-derived parts of `coopnet/skins.h` and `coopnet/skin.c`,
which are under the AI-MP license (see Credits).
