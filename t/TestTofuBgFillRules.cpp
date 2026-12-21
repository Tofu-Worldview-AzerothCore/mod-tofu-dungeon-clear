// Tofu Worldview: the rules of the battleground fill on this server (src/BgQueueFill/TofuBgFillRules.h).

#include "gtest/gtest.h"

#include <array>

#include "BgQueueFill/TofuBgFillRules.h"

using namespace TofuBgFillRules;

TEST(DcTofuBgFillRules, FinalSizeStaysInRangeAndHonorsTheFullChance)
{
    std::uint32_t state = 7;
    int full = 0;
    for (int i = 0; i < 20000; ++i)
    {
        std::uint32_t const n = RollFinalSize(20, 40, 60, 50, state);
        ASSERT_GE(n, 24u);
        ASSERT_LE(n, 40u);
        full += n == 40;
    }
    // Half the matches, plus the even draw's own share of full ones (1 of 17).
    EXPECT_NEAR(full / 20000.0, 0.5 + 0.5 / 17, 0.02);
    EXPECT_EQ(RollFinalSize(5, 10, 60, 100, state), 10u);
    EXPECT_EQ(RollFinalSize(10, 10, 0, 0, state), 10u);
    for (int i = 0; i < 100; ++i)
        EXPECT_GE(RollFinalSize(8, 10, 0, 0, state), 8u);
}

TEST(DcTofuBgFillRules, SmallerSideIsBroughtUpAtOnceWithoutGrowing)
{
    Growth g = NextSize(6, 5, 5, 10, 10, true, 1);
    EXPECT_EQ(g.size, 6u);
    EXPECT_FALSE(g.grew);
    // A person past the size the match was to reach still gets an opponent.
    EXPECT_EQ(NextSize(9, 8, 5, 8, 10, false, 1).size, 9u);
}

TEST(DcTofuBgFillRules, GrowsBothSidesTogetherOnlyWhenDue)
{
    EXPECT_EQ(NextSize(5, 5, 5, 8, 10, false, 1).size, 5u);
    Growth g = NextSize(5, 5, 5, 8, 10, true, 1);
    EXPECT_EQ(g.size, 6u);
    EXPECT_TRUE(g.grew);
    EXPECT_EQ(NextSize(7, 7, 5, 8, 10, true, 4).size, 8u);
    EXPECT_FALSE(NextSize(8, 8, 5, 8, 10, true, 1).grew);
}

TEST(DcTofuBgFillRules, RandomMatchIsRaisedToTheRolledMapsMinimumAtOnce)
{
    Growth g = NextSize(10, 10, 20, 33, 40, true, 4);
    EXPECT_EQ(g.size, 20u);
    EXPECT_FALSE(g.grew);
}

namespace
{
    std::array<double, 6> Shares(bool equalize, double own, double other)
    {
        std::uint32_t state = 99;
        std::array<double, 6> out{};
        for (int i = 0; i < 50000; ++i)
            out[PickTier({7, 24, 38, 24, 7}, equalize, own, other, state)] += 1 / 50000.0;
        return out;
    }
}

TEST(DcTofuBgFillRules, TiersFollowTheWeightsWithTheEqualizerOff)
{
    std::array<double, 6> const s = Shares(false, 100, 200);
    EXPECT_NEAR(s[1], 0.07, 0.01);
    EXPECT_NEAR(s[3], 0.38, 0.01);
    EXPECT_NEAR(s[5], 0.07, 0.01);
}

TEST(DcTofuBgFillRules, EqualizerLeansTowardTheWeakerSide)
{
    std::array<double, 6> const weak = Shares(true, 180, 220);
    std::array<double, 6> const strong = Shares(true, 220, 180);
    EXPECT_GT(weak[5], 0.5);
    EXPECT_LT(weak[1], 0.01);
    EXPECT_GT(strong[1], 0.5);
    EXPECT_LT(strong[5], 0.01);
    // Even sides, and a side with nobody on it, roll plainly.
    EXPECT_NEAR(Shares(true, 200, 200)[3], 0.38, 0.01);
    EXPECT_NEAR(Shares(true, 200, 0)[3], 0.38, 0.01);
}

TEST(DcTofuBgFillRules, ATierWithNoWeightIsNeverPicked)
{
    std::uint32_t state = 3;
    for (int i = 0; i < 5000; ++i)
        EXPECT_NE(PickTier({10, 0, 10, 0, 0}, true, 100, 200, state), 2u);
}
