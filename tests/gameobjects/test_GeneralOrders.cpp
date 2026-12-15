#include <catch2/catch_test_macros.hpp>
#include "gameobjects/players/GeneralOrders.hpp"

TEST_CASE("GeneralOrders - orders are consumed in the order they were given", "[general][orders]")
{
    GeneralOrders orders;
    CHECK(orders.empty());

    GeneralOrder attack{GeneralOrder::Type::AttackCell, .cell = 100};
    GeneralOrder defend{GeneralOrder::Type::DefendZone, .cell = -1, .zoneStartCell = 10, .zoneEndCell = 20};
    orders.push(attack);
    orders.push(defend);
    CHECK_FALSE(orders.empty());

    const GeneralOrder first = orders.pop();
    CHECK(first.type == GeneralOrder::Type::AttackCell);
    CHECK(first.cell == 100);

    const GeneralOrder second = orders.pop();
    CHECK(second.type == GeneralOrder::Type::DefendZone);
    CHECK(orders.empty());
}

TEST_CASE("GeneralOrders - zone helpers work on any corner order", "[general][orders]")
{
    constexpr int width = 64;
    // cells 130 and 267: (2,2) and (11,4)
    CHECK(GeneralOrders::zoneCenterCell(130, 267, width) == (2 + 11) / 2 + (2 + 4) / 2 * width);
    CHECK(GeneralOrders::zoneCenterCell(267, 130, width) == GeneralOrders::zoneCenterCell(130, 267, width));

    CHECK(GeneralOrders::withinZone(134, 130, 267, width));      // (6,2) inside
    CHECK(GeneralOrders::withinZone(258, 130, 267, width));      // (2,4) inside
    CHECK_FALSE(GeneralOrders::withinZone(129, 130, 267, width)); // (1,2) outside
    CHECK_FALSE(GeneralOrders::withinZone(268, 130, 267, width)); // (12,4) outside
}

TEST_CASE("GeneralOrders - the remembered zone is only there when both corners are", "[general][orders]")
{
    GeneralOrders orders;
    CHECK_FALSE(orders.hasDefendZone());
    orders.defendZoneStartCell = 10;
    CHECK_FALSE(orders.hasDefendZone());
    orders.defendZoneEndCell = 20;
    CHECK(orders.hasDefendZone());
}
