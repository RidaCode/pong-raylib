#include "Ball.h"
#include <cstdlib>
#include <iostream>
#include <raylib.h>
#include <raymath.h>
#include <string>

bool hasPlayerScored(const Ball& ball, const Rectangle& scoreArea)
{
    return CheckCollisionCircleRec(
        ball.getPosition(), ball.getRadius(), scoreArea
    );
}

void drawScoreBoard(
    const int gameWindowWidth, std::string_view leftScoreBoardNum,
    std::string_view rightScoreBoardNum
)
{
    DrawText(" - ", gameWindowWidth / 2, 50, 94, WHITE);
    DrawText(
        leftScoreBoardNum.data(), gameWindowWidth / 2 - 200, 50, 94, WHITE
    );
    DrawText(
        rightScoreBoardNum.data(), gameWindowWidth / 2 + 200, 50, 94, WHITE
    );
}

void drawPlayers(
    Rectangle leftPlayer, Color leftPlayerColor, Rectangle rightPlayer,
    Color rightPlayerColor
)
{
    DrawRectangleRec(leftPlayer, leftPlayerColor);
    DrawRectangleRec(rightPlayer, rightPlayerColor);
}

int main(void)
{

    // Window Initialization
    InitWindow(100, 100, "Pong first try");
    SetTargetFPS(60);

    // Current Display
    int currentMonitorIdx = GetCurrentMonitor();
    int displayWidth = GetMonitorWidth(currentMonitorIdx);
    int displayHeight = GetMonitorHeight(currentMonitorIdx);

    // GameWindow
    int gameWindowWidth {displayWidth - 200};
    int gameWindowHeight {displayHeight - 200};

    SetWindowSize(gameWindowWidth, gameWindowHeight);
    SetWindowPosition(
        (displayWidth - gameWindowWidth) / 2,
        (displayHeight - gameWindowHeight) / 2
    );

    // Scoreboard
    int leftPlayerScore {};
    std::string leftScoreBoardNum = std::to_string(leftPlayerScore);

    int rightPlayerScore {};
    std::string rightScoreBoardNum = std::to_string(rightPlayerScore);

    // PLAYERS
    constexpr int playersHeight {200};
    constexpr int playersWidth {30};

    // left player
    constexpr int playerLeftOffset {100};
    Rectangle leftPlayer {};
    leftPlayer.height = playersHeight;
    leftPlayer.width = playersWidth;
    leftPlayer.x = playerLeftOffset;
    leftPlayer.y = static_cast<float>(gameWindowHeight) / 2.0f;

    // right player
    const float playerRightOffset {
        static_cast<float>(gameWindowWidth) - 130.0f
    };
    Rectangle rightPlayer;
    rightPlayer.height = playersHeight;
    rightPlayer.width = playersWidth;
    rightPlayer.x = playerRightOffset;
    rightPlayer.y = static_cast<float>(gameWindowHeight) / 2.0f;

    Vector2 centerOfGameWindow {
        static_cast<float>(gameWindowWidth) / 2.0f,
        static_cast<float>(gameWindowHeight) / 2.0f
    };
    Vector2 randomAngledVel {Vector2Scale(
        Vector2Normalize(
            {static_cast<float>(rand()) / static_cast<float>(-RAND_MAX),
             static_cast<float>(rand()) / static_cast<float>(RAND_MAX)}
        ),
        2000.0f
    )};

    Ball theBall {};
    theBall.setPosition(centerOfGameWindow);
    theBall.setColor(WHITE);
    theBall.setRadius(20.0f);
    theBall.setVelocity(randomAngledVel);

    // Score Boundries
    Rectangle leftScoreBoundry;
    leftScoreBoundry.height = static_cast<float>(gameWindowHeight);
    leftScoreBoundry.width = 2.0f;
    leftScoreBoundry.x = 0;
    leftScoreBoundry.y = 0;

    Rectangle rightScoreBoundry;
    rightScoreBoundry.height = static_cast<float>(gameWindowHeight);
    rightScoreBoundry.width = 2.0f;
    rightScoreBoundry.x = static_cast<float>(gameWindowWidth) - 2.0f;
    rightScoreBoundry.y = 0;

    // GameLoop updating each frame
    while (!WindowShouldClose()) {
        BeginDrawing();

        ClearBackground(BLACK);

        // Score board top
        leftScoreBoardNum = std::to_string(leftPlayerScore);
        rightScoreBoardNum = std::to_string(rightPlayerScore);

        // Drawing
        drawScoreBoard(gameWindowWidth, leftScoreBoardNum, rightScoreBoardNum);
        drawPlayers(leftPlayer, BLUE, rightPlayer, RED);
        theBall.draw();

        // Ball Movement
        theBall.move();

        // Right Player AI
        float rightPlayerCenter {rightPlayer.height / 2};
        rightPlayer.y = theBall.getPosition().y - rightPlayerCenter;

        // Left Player AI
        // float leftPlayerCenter{leftPlayer.height / 2};
        // leftPlayer.y = theBall.pos.y - leftPlayerCenter + 61.0f;

        // Ball Relection
        theBall.reflectOnPlayer(leftPlayer);
        theBall.reflectOnPlayer(rightPlayer);

        // [[maybe_unused]]
        // float leftPlayerBottomShoulderHitPoint {theBall.pos.y - 210.0f};
        //
        // [[maybe_unused]]
        // float leftPlayerTopShoulderHitPoint {theBall.pos.y + 10.0f};

        theBall.reflectOnWall(static_cast<float>(gameWindowHeight));

        // Player movement
        float playerMovementSpeed {1500 * GetFrameTime()};
        if (IsKeyDown(KEY_W)) {
            leftPlayer.y -= playerMovementSpeed;
        }

        if (IsKeyDown(KEY_S)) {
            leftPlayer.y += playerMovementSpeed;
        }

        // Scoring Mechanics
        if (hasPlayerScored(theBall, rightScoreBoundry)) {
            leftPlayerScore += 1;
            // restart the game
            theBall.setPosition(centerOfGameWindow);
        }

        if (hasPlayerScored(theBall, leftScoreBoundry)) {
            rightPlayerScore += 1;
            // restart the game
            theBall.setPosition(centerOfGameWindow);
        }

        EndDrawing();
    }
}
