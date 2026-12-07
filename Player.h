#pragma once
#include <raylib.h>

class WindowManager;

class Player {
  public:
    enum Type { playable, bot };

    Player(const WindowManager& windowManager);

    Rectangle& getShape();
    Color getColor();
    float getMovementSpeed();
    int getScore();

    void setShape(Rectangle shape);
    void setColor(Color color);
    void setMovementSpeed(float speed);
    void setScore(int score);

  private:
    static unsigned sId;
    Rectangle m_shape {};
    Color m_color {};
    float m_movementSpeed {1500};
    int m_score {};
};
