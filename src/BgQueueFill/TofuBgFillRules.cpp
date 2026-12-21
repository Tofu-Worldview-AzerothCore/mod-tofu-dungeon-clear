/*
 * Tofu Worldview: see TofuBgFillRules.h.
 */

#include "BgQueueFill/TofuBgFillRules.h"

#include <algorithm>
#include <cmath>

#include "DungeonQueueFill/DcDungeonQueueFillPlanner.h"

namespace TofuBgFillRules
{
    using DcDungeonQueueFillPlanner::NextRand;

    namespace
    {
        constexpr double kFullLeanGap = 0.10;  // share of the average item level
        constexpr double kFullLean = 2.0;      // exponent per tier step at the full lean
    }

    std::uint32_t RollFinalSize(std::uint32_t popSize, std::uint32_t maxPerTeam, std::uint32_t minPct,
                                std::uint32_t fullChance, std::uint32_t& state)
    {
        std::uint32_t const low = std::min(maxPerTeam, std::max(popSize, (maxPerTeam * std::min(minPct, 100u) + 99) / 100));
        // Both draws are always made, so one setting does not shift the other's stream.
        std::uint32_t const full = NextRand(state) % 100;
        std::uint32_t const draw = NextRand(state) % (maxPerTeam - low + 1);
        return full < fullChance ? maxPerTeam : low + draw;
    }

    Growth NextSize(std::uint32_t alliance, std::uint32_t horde, std::uint32_t floor, std::uint32_t finalSize,
                    std::uint32_t maxPerTeam, bool growthDue, std::uint32_t batch)
    {
        Growth g;
        g.size = std::min(maxPerTeam, std::max({alliance, horde, floor}));
        std::uint32_t const top = std::min(finalSize, maxPerTeam);
        if (growthDue && alliance == horde && g.size == alliance && g.size < top)
        {
            g.size = std::min(top, g.size + std::max(batch, 1u));
            g.grew = true;
        }
        return g;
    }

    std::uint32_t PickTier(std::vector<std::uint32_t> const& weights, bool equalize, double own, double other,
                           std::uint32_t& state)
    {
        double lean = 0.0;
        if (equalize && own > 0.0 && other > 0.0)
            lean = std::clamp((other - own) / ((own + other) / 2.0 * kFullLeanGap), -1.0, 1.0) * kFullLean;

        std::vector<double> leaned;
        double sum = 0.0;
        for (std::size_t i = 0; i < weights.size(); ++i)
        {
            leaned.push_back(weights[i] * std::exp(lean * static_cast<double>(i)));
            sum += leaned.back();
        }

        double roll = NextRand(state) / 4294967296.0 * sum;
        std::uint32_t last = 1;
        for (std::size_t i = 0; i < leaned.size(); ++i)
        {
            if (leaned[i] <= 0.0)
                continue;
            last = static_cast<std::uint32_t>(i) + 1;
            if (roll < leaned[i])
                return last;
            roll -= leaned[i];
        }
        return last;
    }
}
