# mod-dungeon-clear

Fork of [mod-dungeon-clear](https://github.com/jrad7/mod-dungeon-clear) by Jared Wright, which has a bot tank lead its party through a whole dungeon and fills dungeon and battleground queues with bots. This fork runs dungeons for autonomous parties and fills battlegrounds more naturally.

<!-- screenshot: A battleground scoreboard with even teams of bots (docs/mod-dungeon-clear.png) -->

- A party from mod-autonomous-altbots queues for a dungeon and the clear starts by itself.
- Bots already out in the world join a battleground before spare bots are used.
- Spare bots get varied gear, and a match starts small and grows one bot per side at a time.

## Install

Clone into your AzerothCore source: `git clone https://github.com/Tofu-Worldview-AzerothCore/mod-tofu-dungeon-clear modules/mod-dungeon-clear`, re-run CMake, and rebuild. Copy `conf/mod_dungeon_clear.conf.dist` to `mod_dungeon_clear.conf`.

Requires the [Tofu Worldview fork of mod-playerbots](https://github.com/Tofu-Worldview-AzerothCore/mod-tofu-playerbots). Party dungeons need [mod-autonomous-altbots](https://github.com/Tofu-Worldview-AzerothCore/mod-tofu-autonomous-altbots).

License: AGPL-3.0. Maintained for [Tofu Worldview](https://github.com/Tofu-Worldview-AzerothCore).
