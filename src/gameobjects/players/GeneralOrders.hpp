/**
 * @file GeneralOrders.hpp
 *
 * Dune 2 - The Maker
 *
 * @author Stefan Hendriks & the D2TM Team
 * @www http://www.dune2themaker.com
 * @copyright Copyright (c) 2002 - 2026 Stefan Hendriks and contributors
 * @license This software is released under the MIT License. See LICENSE.md.
 *
 * Note: Dune 2 is a trademark of Westwood Studios/Electronic Arts.
 *
 * This is a non-commercial educational project.
 */

#pragma once

#include <vector>

// General of Dune: the orders a human General gives to an AI player. The human fills the
// queue (G + click/drag on the map), the player's brain drains it and acts on each order.
struct GeneralOrder {
    enum class Type { AttackCell, DefendZone };
    Type type;
    int cell = -1;           // AttackCell: the cell to move on (and attack what is there)
    int zoneStartCell = -1;  // DefendZone: two opposite corners of the zone to hold
    int zoneEndCell = -1;
};

class GeneralOrders {
public:
    void push(const GeneralOrder &order) { m_queue.push_back(order); }

    bool empty() const { return m_queue.empty(); }

    GeneralOrder pop() {
        GeneralOrder order = m_queue.front();
        m_queue.erase(m_queue.begin());
        return order;
    }

    // the last orders, kept for drawing markers and for defend-zone upkeep
    int lastAttackCell = -1;
    int defendZoneStartCell = -1;
    int defendZoneEndCell = -1;

    bool hasDefendZone() const {
        return defendZoneStartCell > -1 && defendZoneEndCell > -1;
    }

    // is the cell within the rectangle between the two corner cells; mapWidth in cells
    static bool withinZone(int cell, int startCell, int endCell, int mapWidth) {
        const int x = cell % mapWidth;
        const int y = cell / mapWidth;
        const int startX = startCell % mapWidth;
        const int startY = startCell / mapWidth;
        const int endX = endCell % mapWidth;
        const int endY = endCell / mapWidth;
        return x >= std::min(startX, endX) && x <= std::max(startX, endX)
            && y >= std::min(startY, endY) && y <= std::max(startY, endY);
    }

    // center cell of the zone between the two corner cells; mapWidth in cells
    static int zoneCenterCell(int startCell, int endCell, int mapWidth) {
        const int startX = startCell % mapWidth;
        const int startY = startCell / mapWidth;
        const int endX = endCell % mapWidth;
        const int endY = endCell / mapWidth;
        return ((startY + endY) / 2) * mapWidth + (startX + endX) / 2;
    }

private:
    std::vector<GeneralOrder> m_queue;
};
