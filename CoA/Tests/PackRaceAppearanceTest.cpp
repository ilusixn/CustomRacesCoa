#include "CoA/Source/Modules/Esteria/CreatureAppearance.h"
#include "CoA/Tests/TestMain.h"

COA_TEST(EveryPackRaceUsesTheCreatureAppearanceForBothGenders) {
    for (unsigned race = 80; race <= 96; ++race) {
        CHECK(CreatureAppearance::NewPackRace(race));
        CHECK(CreatureAppearance::Uses(race));
        CHECK(CreatureAppearance::GenderAllowed(race, 0));
        CHECK(CreatureAppearance::GenderAllowed(race, 1));
    }
    CHECK(!CreatureAppearance::NewPackRace(79));
    CHECK(!CreatureAppearance::NewPackRace(97));
}

COA_TEST(APackRaceOffersTheSkinsAndDetailsItsOwnFileHas) {
    CHECK(CreatureAppearance::Options(81, 0)[0].count == 10);
    CHECK(CreatureAppearance::Options(83, 1)[0].count == 64);
    CHECK(CreatureAppearance::PackControlCount(80, 0) == 1);
    CHECK(CreatureAppearance::PackControlCount(80, 1) == 2);
    CHECK(CreatureAppearance::PackControlCount(84, 0) == 5);
    CHECK(CreatureAppearance::PackControlCount(82, 0) == 2);
    CHECK(CreatureAppearance::PackControlCount(82, 1) == 1);
    CHECK(CreatureAppearance::Options(92, 0)[0].count == 14);
    CHECK(CreatureAppearance::Options(92, 0)[1].count == 8);
    CHECK(CreatureAppearance::PackControlCount(92, 0) == 2);
    CHECK(CreatureAppearance::Options(93, 0)[0].count == 8);
    CHECK(CreatureAppearance::PackControlCount(94, 0) == 2);
    CHECK(CreatureAppearance::Options(94, 0)[1].count == 8);
    CHECK(CreatureAppearance::Options(94, 1)[0].count == 7);
    CHECK(CreatureAppearance::Options(95, 0)[0].count == 7);
    CHECK(CreatureAppearance::Options(96, 1)[0].count == 18);
    CHECK(CreatureAppearance::PackControlCount(96, 0) == 2);
}

COA_TEST(APackRaceKeepsTheUnusedStockFieldsOutOfItsValidation) {
    CHECK(CreatureAppearance::Validate(81, 0, {9, 4, 7, 2, 1}));
    CHECK(!CreatureAppearance::Validate(81, 0, {10, 0, 0, 0, 0}));
    CHECK(CreatureAppearance::Validate(91, 1, {8, 4, 3, 0, 0}));
    CHECK(!CreatureAppearance::Validate(91, 1, {8, 5, 0, 0, 0}));
}
