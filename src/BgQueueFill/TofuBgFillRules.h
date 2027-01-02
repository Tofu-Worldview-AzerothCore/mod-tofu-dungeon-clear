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

    // The level of one new bot: bracketMin to bracketMax, each weighed 2^(-|level - center| / halfLife), so the
    // levels around `center` are the common ones and every level of the bracket stays possible. halfLife 0 gives center.
    std::uint32_t RollLevel(std::uint32_t bracketMin, std::uint32_t bracketMax, double center, double halfLife,
                            std::uint32_t& state);

    // A draw from the standard normal distribution.
    double RollNormal(std::uint32_t& state);

    // The gear tier (1 to 9) of one new bot: normal around `center` with standard deviation `spread`.
    std::uint32_t RollTier(double center, double spread, std::uint32_t& state);

    // One worn item, for reading what tier a character's gear amounts to. Quality as ItemQualities, 7 an heirloom.
    struct Worn
    {
        std::uint32_t quality = 0;
        std::uint32_t itemLevel = 0;
        std::uint32_t requiredLevel = 0;  // 0: none
        bool enchanted = false;
        bool mayBeEmpty = false;          // a slot many characters of the level leave empty, not counted while empty
        bool empty = true;
    };

    // The tier (1 to 9, not rounded) of a character of `level` wearing `worn`. Each slot scores by quality (gray and
    // white 1, green 3, blue 5, epic 6, heirloom 8), 1 more when enchanted, and loses up to 2 for an item far below the
    // level. At level 80 an average item level of 200 or more gives tiers 6 to 9 by the elites' item level windows.
    double TierOfGear(std::uint32_t level, std::vector<Worn> const& worn);
}

#endif
