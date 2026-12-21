/*
 * Tofu Worldview: the rules mod-dungeon-clear's battleground fill follows on this server, without any engine header so
 * t/TestTofuBgFillRules.cpp can pin them. DcBgQueueFillJob turns them into logins, gear rolls, and joins.
 */

#ifndef _TOFU_BG_FILL_RULES_H
#define _TOFU_BG_FILL_RULES_H

#include <cstdint>
#include <vector>

namespace TofuBgFillRules
{
    // How many a side a match grows to: the maximum in `fullChance` percent of matches, else an even draw between
    // `minPct` percent of the maximum and the maximum. Never below `popSize`.
    std::uint32_t RollFinalSize(std::uint32_t popSize, std::uint32_t maxPerTeam, std::uint32_t minPct,
                                std::uint32_t fullChance, std::uint32_t& state);

    // The size both sides should have now. Sides are never left unequal: the smaller one is brought up to the larger
    // one, and both to `floor` (the map's minimum), at once. Only when they already match and `growthDue` is set do
    // both grow, by `batch`, up to `finalSize`.
    struct Growth
    {
        std::uint32_t size = 0;  // both sides, after what is missing has joined
        bool grew = false;       // the growth step was used, so its timer starts again
    };
    Growth NextSize(std::uint32_t alliance, std::uint32_t horde, std::uint32_t floor, std::uint32_t finalSize,
                    std::uint32_t maxPerTeam, bool growthDue, std::uint32_t batch);

    // The gear tier (1 to weights.size()) of one new class bot.
    //
    // Without the equalizer: a plain draw from `weights`. With it, the weights lean toward the high tiers when the
    // bot's side has the lower average item level and toward the low tiers when it has the higher one. A gap of a
    // tenth of the average gives the full lean. `own` or `other` 0 (nobody there yet) means no lean.
    std::uint32_t PickTier(std::vector<std::uint32_t> const& weights, bool equalize, double own, double other,
                           std::uint32_t& state);
}

#endif
