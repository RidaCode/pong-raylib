#include "Ball.h"
#include "Player.h"
#include "WindowManager.h"
#include <raylib.h>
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
    WindowManager windowManager {};

    int leftPlayerScore {};
    std::string leftScoreBoardNum = std::to_string(leftPlayerScore);

    int rightPlayerScore {};
    std::string rightScoreBoardNum = std::to_string(rightPlayerScore);

    Player leftPlayer {windowManager};
    Player rightPlayer {windowManager};

    Vector2 randomAngledVel {Vector2Scale(
        Vector2Normalize(
            {static_cast<float>(rand()) / static_cast<float>(-RAND_MAX),
             static_cast<float>(rand()) / static_cast<float>(RAND_MAX)}
        ),
        2000.0f
    )};

    Ball theBall {};
    theBall.setPosition(windowManager.getGameWindowCenter());
    theBall.setColor(WHITE);
    theBall.setRadius(20.0f);
    theBall.setVelocity(randomAngledVel);

    // Score Boundries
    Rectangle leftScoreBoundry;
    leftScoreBoundry.height
        = static_cast<float>(windowManager.getGameWindowHeight());
    leftScoreBoundry.width = 2.0f;
    leftScoreBoundry.x = 0;
    leftScoreBoundry.y = 0;

    Rectangle rightScoreBoundry;
    rightScoreBoundry.height
        = static_cast<float>(windowManager.getGameWindowHeight());
    rightScoreBoundry.width = 2.0f;
    rightScoreBoundry.x
        = static_cast<float>(windowManager.getGameWindowWidth()) - 2.0f;
    rightScoreBoundry.y = 0;

    // GameLoop updating each frame
    while (!WindowShouldClose()) {
        BeginDrawing();

        ClearBackground(BLACK);

        // Score board top
        leftScoreBoardNum = std::to_string(leftPlayerScore);
        rightScoreBoardNum = std::to_string(rightPlayerScore);

        // Drawing
        drawScoreBoard(
            windowManager.getGameWindowWidth(), leftScoreBoardNum,
            rightScoreBoardNum
        );
        drawPlayers(
            leftPlayer.getShape(), leftPlayer.getColor(),
            rightPlayer.getShape(), rightPlayer.getColor()
        );
        theBall.draw();

        // Ball Movement
        theBall.move();

        // Right Player AI
        float rightPlayerCenter {rightPlayer.getShape().height / 2};
        rightPlayer.getShape().y = theBall.getPosition().y - rightPlayerCenter;

        // Left Player AI
        // float leftPlayerCenter{leftPlayer.height / 2};
        // leftPlayer.y = theBall.pos.y - leftPlayerCenter + 61.0f;

        // Ball Relection
        theBall.reflectOnPlayer(leftPlayer.getShape());
        theBall.reflectOnPlayer(rightPlayer.getShape());

        // [[maybe_unused]]
        // float leftPlayerBottomShoulderHitPoint {theBall.pos.y - 210.0f};
        //
        // [[maybe_unused]]
        // float leftPlayerTopShoulderHitPoint {theBall.pos.y + 10.0f};

        theBall.reflectOnWall(
            static_cast<float>(windowManager.getGameWindowHeight())
        );

        // Player movement
        leftPlayer.setMovementSpeed(1500);
        if (IsKeyDown(KEY_W)) {
            leftPlayer.getShape().y -= leftPlayer.getMovementSpeed();
        }

        if (IsKeyDown(KEY_S)) {
            leftPlayer.getShape().y += leftPlayer.getMovementSpeed();
        }

        // Scoring Mechanics
        if (hasPlayerScored(theBall, rightScoreBoundry)) {
            leftPlayerScore += 1;
            // restart the game
            theBall.setPosition(windowManager.getGameWindowCenter());
        }

        if (hasPlayerScored(theBall, leftScoreBoundry)) {
            rightPlayerScore += 1;
            // restart the game
            theBall.setPosition(windowManager.getGameWindowCenter());
        }

        EndDrawing();
    }
}
