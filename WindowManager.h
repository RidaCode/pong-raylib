#pragma once
#include "Player.h"
#include <iostream>
#include <raylib.h>

class WindowManager {
  public:
    WindowManager()
    {
        // Window Initialization
        InitWindow(100, 100, "Pong first try");
        SetTargetFPS(60);

        // Current Display
        int currentMonitorIdx {GetCurrentMonitor()};
        m_currentMonitorIdx = currentMonitorIdx;

        int displayWidth {GetMonitorWidth(currentMonitorIdx)};
        m_displayWidth = displayWidth;

        int displayHeight {GetMonitorHeight(currentMonitorIdx)};
        m_displayHeight = displayHeight;

        // GameWindow
        int gameWindowWidth {displayWidth - 200};
        m_gameWindowWidth = gameWindowWidth;

        int gameWindowHeight {displayHeight - 200};
        m_gameWindowHeight = gameWindowHeight;

        SetWindowSize(gameWindowWidth, gameWindowHeight);
        SetWindowPosition(
            (displayWidth - gameWindowWidth) / 2,
            (displayHeight - gameWindowHeight) / 2
        );
    };

    ~WindowManager()
    {
        CloseWindow();
    };

    // Display
    int getCurrentMonitorIdx() const
    {
        return m_currentMonitorIdx;
    }
    int getDisplayWidth() const
    {
        return m_displayWidth;
    }
    int getDisplayHeight() const
    {
        return m_displayHeight;
    }
    Vector2 getDisplayCenter() const
    {
        return {
            static_cast<float>(m_displayWidth) / 2.0f,
            static_cast<float>(m_displayHeight) / 2.0f
        };
    };

    // GameWindow
    int getGameWindowWidth() const
    {
        return m_gameWindowWidth;
    };
    int getGameWindowHeight() const
    {
        return m_gameWindowHeight;
    };

    Vector2 getGameWindowCenter() const
    {
        return {
            static_cast<float>(m_gameWindowWidth) / 2.0f,
            static_cast<float>(m_gameWindowHeight) / 2.0f
        };
    };

    void printWindowDetails()
    {
        std::cout << "m_currentMonitorIdx " << m_currentMonitorIdx << std::endl;
        std::cout << "m_displayWidth " << m_displayWidth << std::endl;
        std::cout << "m_displayHeight " << m_displayHeight << std::endl;
        std::cout << "m_gameWindowWidth " << m_gameWindowWidth << std::endl;
        std::cout << "m_gameWindowHeight " << m_gameWindowHeight << std::endl;
        std::cout << "getGameWindowCeterXY(): " << getGameWindowCenter().x
                  << '/' << getGameWindowCenter().y << std::endl;
    }

    friend class Player;

  private:
    // Display
    int m_currentMonitorIdx {};
    int m_displayWidth {};
    int m_displayHeight {};

    // GameWindow
    int m_gameWindowWidth {};
    int m_gameWindowHeight {};
};
