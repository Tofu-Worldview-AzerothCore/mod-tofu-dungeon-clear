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
        constexpr std::uint32_t kTiers = 9;
        constexpr double kTwoPi = 6.283185307179586;

        double Uniform(std::uint32_t& state) { return (NextRand(state) + 0.5) / 4294967296.0; }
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

    std::uint32_t RollLevel(std::uint32_t bracketMin, std::uint32_t bracketMax, double center, double halfLife,
                            std::uint32_t& state)
    {
        std::uint32_t const top = std::max(bracketMin, bracketMax);
        double const mid = std::clamp(center, static_cast<double>(bracketMin), static_cast<double>(top));
        double const roll = Uniform(state);
        if (halfLife <= 0.0)
            return static_cast<std::uint32_t>(std::lround(mid));

        std::vector<double> weights;
        double sum = 0.0;
        for (std::uint32_t level = bracketMin; level <= top; ++level)
        {
            weights.push_back(std::pow(2.0, -std::abs(level - mid) / halfLife));
            sum += weights.back();
        }

        double left = roll * sum;
        for (std::size_t i = 0; i < weights.size(); ++i)
        {
            if (left < weights[i])
                return bracketMin + static_cast<std::uint32_t>(i);
            left -= weights[i];
        }
        return top;
    }

    double RollNormal(std::uint32_t& state)
    {
        // Box-Muller. Two draws in a fixed order.
        double const a = Uniform(state);
        double const b = Uniform(state);
        return std::sqrt(-2.0 * std::log(a)) * std::cos(kTwoPi * b);
    }

    std::uint32_t RollTier(double center, double spread, std::uint32_t& state)
    {
        double const value = center + RollNormal(state) * std::max(spread, 0.0);
        return static_cast<std::uint32_t>(std::clamp(std::lround(value), 1l, static_cast<long>(kTiers)));
    }

    double TierOfGear(std::uint32_t level, std::vector<Worn> const& worn)
    {
        double score = 0.0;
        double itemLevels = 0.0;
        std::uint32_t slots = 0;
        std::uint32_t items = 0;
        for (Worn const& item : worn)
        {
            if (item.empty)
            {
                slots += item.mayBeEmpty ? 0 : 1;
                continue;
            }
            ++slots;
            ++items;
            bool const heirloom = item.quality >= 7;
            double slot = heirloom ? 8.0 : item.quality >= 4 ? 6.0 : item.quality == 3 ? 5.0 : item.quality == 2 ? 3.0 : 1.0;
            if (item.enchanted)
                slot += 1.0;
            if (!heirloom && item.requiredLevel && level > item.requiredLevel + 3)
                slot -= std::min(2.0, (level - item.requiredLevel - 3) / 4.0);
            score += slot;
            itemLevels += item.itemLevel;
        }
        if (!slots)
            return 1.0;

        double const tier = std::clamp(score / slots, 1.0, static_cast<double>(kTiers));
        if (level < 80 || !items)
            return tier;

        double const average = itemLevels / items;
        if (average >= 258)
            return 9.0;
        if (average >= 239)
            return 8.0;
        if (average >= 219)
            return 7.0;
        if (average >= 200)
            return 6.0;
        return std::min(tier, 5.0);
    }
}
