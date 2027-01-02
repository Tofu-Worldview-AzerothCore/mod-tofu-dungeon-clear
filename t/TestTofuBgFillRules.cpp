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

TEST(DcTofuBgFillRules, LevelsCenterOnThePlayersAndKeepTheWholeBracket)
{
    std::uint32_t state = 99;
    std::array<double, 20> share{};
    for (int i = 0; i < 100000; ++i)
        share[RollLevel(10, 19, 19, 1.5, state)] += 1 / 100000.0;
    EXPECT_NEAR(share[19], 0.374, 0.01);
    EXPECT_NEAR(share[18], 0.235, 0.01);
    EXPECT_GT(share[10], 0.002);
    EXPECT_EQ(RollLevel(10, 19, 15, 0, state), 15u);
}

TEST(DcTofuBgFillRules, TiersAreNormalAroundTheCenterAndClipped)
{
    std::uint32_t state = 5;
    double sum = 0;
    for (int i = 0; i < 50000; ++i)
    {
        std::uint32_t const tier = RollTier(5, 1.2, state);
        ASSERT_GE(tier, 1u);
        ASSERT_LE(tier, 9u);
        sum += tier;
    }
    EXPECT_NEAR(sum / 50000, 5.0, 0.05);
    EXPECT_EQ(RollTier(20, 0, state), 9u);
}

TEST(DcTofuBgFillRules, WornGearReadsAsATier)
{
    Worn const empty;
    Worn green{2, 20, 17, false, false, false};
    Worn twink{7, 1, 0, true, false, false};
    EXPECT_NEAR(TierOfGear(19, {green, green}), 3.0, 0.01);
    EXPECT_NEAR(TierOfGear(19, {twink, twink}), 9.0, 0.01);
    EXPECT_LT(TierOfGear(19, {green, empty}), 2.0);
    Worn ring = empty;
    ring.mayBeEmpty = true;
    EXPECT_NEAR(TierOfGear(19, {green, ring}), 3.0, 0.01);
    Worn icc{4, 264, 80, true, false, false};
    EXPECT_EQ(TierOfGear(80, {icc}), 9.0);
}
