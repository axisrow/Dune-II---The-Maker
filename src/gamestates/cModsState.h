/**
 * @file cModsState.h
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

#include "cGameState.h"
class cKeyboardEvent;
#include "gui/GuiButton.h"
struct s_MouseEvent;

#include <memory>
#include <string>
#include <vector>

class cTextDrawer;
class cGameSettings;
class GameStateTransition;
class cMouse;

/**
 * Mods menu: lists the directories under mods/ that hold a rules set (a houses.ini) and lets
 * the player pick one as the rules directory of the next game launch (the rule tables load
 * once at startup, so a switch takes effect after a restart). Selecting writes RulesDirectory
 * like the -game flag and the RulesDirectory setting do; preferences save it on exit.
 */
class cModsState : public cGameState {

public:
    explicit cModsState(sGameServices* services);
    ~cModsState() override;

    void thinkFast() override;
    void think() override {}
    void draw() const override;

    void onNotifyMouseEvent(const s_MouseEvent &event) override;
    void onNotifyKeyboardEvent(const cKeyboardEvent &event) override;

    eGameStateType getType() override;

private:
    cTextDrawer* m_textDrawer = nullptr;
    cGameSettings* m_settings = nullptr;
    GameStateTransition* m_stateTransitions = nullptr;
    cMouse* m_mouse = nullptr;

    // one button per mod, plus "Base game" and "Back"
    std::vector<std::unique_ptr<GuiButton> > m_buttons;
    std::vector<std::string> m_modNames;
    int m_selectedRow = -1; // row index into the drawn list that matches the current rules directory
    int m_titleY = 0;
    int m_listY = 0;

    void selectMod(int row);
};
