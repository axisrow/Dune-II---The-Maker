/**
 * @file cModsState.cpp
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

#include "cModsState.h"
#include "game/cGameSettings.h"

#include "controls/eKeyAction.h"
#include "drawers/cTextDrawer.h"
#include "context/GameContext.hpp"
#include "context/TextContext.hpp"
#include "game/GameStateTransition.hpp"
#include "controls/cMouse.h"
#include "controls/cKeyboardEvent.h"
#include "controls/sMouseEvent.h"
#include "include/cAssert.h"
#include "include/sGameServices.h"
#include "include/eGameState.h"

#include <algorithm>
#include <filesystem>

namespace {
constexpr const char *MODS_DIRECTORY = "mods";
constexpr int ROW_HEIGHT = 22;
}

cModsState::cModsState(sGameServices* services) :
    cGameState(services),
    m_textDrawer(m_ctx->getTextContext()->getBeneTextDrawer()),
    m_settings(services->settings),
    m_stateTransitions(services->stateTransitions),
    m_mouse(services->mouse)
{
    d2tm_assert(m_textDrawer != nullptr);
    d2tm_assert(m_settings != nullptr);
    d2tm_assert(m_stateTransitions != nullptr);

    const int screenW = m_settings->getScreenW();

    m_titleY = 40;
    m_listY = m_titleY + 3 * ROW_HEIGHT;

    // mods are directories under mods/ that hold a houses.ini (the anchor file of a rules set)
    std::vector<std::string> names;
    std::error_code error;
    for (const auto &entry : std::filesystem::directory_iterator(MODS_DIRECTORY, error)) {
        if (!entry.is_directory()) continue;
        if (!std::filesystem::exists(entry.path() / "houses.ini")) continue;
        names.push_back(entry.path().filename().string());
    }
    std::sort(names.begin(), names.end());
    m_modNames = names;

    const std::string &current = m_settings->getRulesDirectory();

    int buttonWidth = 320;
    int buttonX = (screenW / 2) - (buttonWidth / 2);

    int row = 0;

    // "Base game" resets the rules directory to the shipped rules
    {
        cRectangle rect(buttonX, m_listY + row * ROW_HEIGHT, buttonWidth, ROW_HEIGHT);
        auto button = GuiButtonBuilder()
            .withRect(rect)
            .withLabel("Base game")
            .withTextDrawer(m_textDrawer)
            .withRenderer(m_sdlDrawer)
            .withTheme(cGuiThemeBuilder().light().build())
            .withKind(GuiRenderKind::TRANSPARENT_WITHOUT_BORDER)
            .onClick([this]() { selectMod(-1); })
            .build();
        if (current == ".") m_selectedRow = row;
        m_buttons.push_back(std::move(button));
        row++;
    }

    for (const auto &name : m_modNames) {
        const std::string path = (std::filesystem::path(MODS_DIRECTORY) / name).string();
        cRectangle rect(buttonX, m_listY + row * ROW_HEIGHT, buttonWidth, ROW_HEIGHT);
        auto button = GuiButtonBuilder()
            .withRect(rect)
            .withLabel(name)
            .withTextDrawer(m_textDrawer)
            .withRenderer(m_sdlDrawer)
            .withTheme(cGuiThemeBuilder().light().build())
            .withKind(GuiRenderKind::TRANSPARENT_WITHOUT_BORDER)
            .onClick([this, row]() { selectMod(row); })
            .build();
        if (current == path) m_selectedRow = row;
        m_buttons.push_back(std::move(button));
        row++;
    }

    int backButtonY = m_settings->getScreenH() - 21;
    cRectangle backButtonRect(0, backButtonY, m_textDrawer->getTextLength(" Back"), 21);
    auto backButton = GuiButtonBuilder()
        .withRect(backButtonRect)
        .withLabel("Back")
        .withTextDrawer(m_textDrawer)
        .withRenderer(m_sdlDrawer)
        .withTheme(cGuiThemeBuilder().light().build())
        .withKind(GuiRenderKind::TRANSPARENT_WITHOUT_BORDER)
        .onClick([this]() {
            m_stateTransitions->setNextStateWithFade(eGameState::MENU);
        })
        .build();
    m_buttons.push_back(std::move(backButton));
}

cModsState::~cModsState() = default;

void cModsState::thinkFast() {}

void cModsState::selectMod(int row)
{
    // row -1 is the base game; rows above map 1:1 onto m_modNames
    std::string path = ".";
    if (row >= 0 && row < static_cast<int>(m_modNames.size())) {
        path = (std::filesystem::path(MODS_DIRECTORY) / m_modNames[row]).string();
    }
    m_settings->setRulesDirectory(path);
    m_selectedRow = row;
}

void cModsState::draw() const
{
    int screenW = m_settings->getScreenW();

    m_textDrawer->drawTextCentered("Mods", m_titleY, Color::Yellow);

    int hintY = m_titleY + ROW_HEIGHT;
    m_textDrawer->drawTextCentered("A mod is a directory under mods/ holding a full rules set.", hintY, Color::White);
    m_textDrawer->drawTextCentered("Your pick takes effect after restarting the game.", hintY + ROW_HEIGHT, Color::White);

    // marker next to the selected row (buttons render their own labels); +7 centers it on the label
    if (m_selectedRow >= 0) {
        int markerX = (screenW / 2) - 176;
        m_textDrawer->drawText(markerX, m_listY + m_selectedRow * ROW_HEIGHT + 7, Color::Yellow, "*");
    }

    if (m_modNames.empty()) {
        m_textDrawer->drawTextCentered("(no mods found)", m_listY + static_cast<int>(m_buttons.size()) * ROW_HEIGHT, Color::Yellow);
    }

    for (const auto &button : m_buttons) {
        button->draw();
    }
    m_mouse->draw();
}

void cModsState::onNotifyMouseEvent(const s_MouseEvent &event)
{
    for (auto &button : m_buttons) {
        button->onNotifyMouseEvent(event);
    }
}

void cModsState::onNotifyKeyboardEvent(const cKeyboardEvent &event)
{
    if (event.isAction(eKeyAction::MENU_BACK)) {
        m_stateTransitions->setNextStateWithFade(eGameState::MENU);
    }
}

eGameStateType cModsState::getType()
{
    return GAMESTATE_MODS;
}
