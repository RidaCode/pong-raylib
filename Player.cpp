#include "Player.h"
#include "WindowManager.h"

unsigned Player::sId = 0;

Player::Player(const WindowManager& windowManager)
{

    this->m_shape.height = 200;
    this->m_shape.width = 30;
    this->m_shape.y = windowManager.getGameWindowCenter().y;

    if (sId == Player::playable) {
        this->m_shape.x = 100;
        this->m_color = BLUE;
    }
    else if (sId == Player::bot) {
        this->m_shape.x
            = static_cast<float>(windowManager.getGameWindowWidth()) - 130.0f;
        this->m_color = RED;
    }
    sId++;
};

Rectangle& Player::getShape()
{
    return m_shape;
};
Color Player::getColor()
{
    return m_color;
};
float Player::getMovementSpeed()
{
    return m_movementSpeed;
};
int Player::getScore()
{
    return m_score;
};
void Player::setShape(Rectangle shape)
{
    m_shape = shape;
};

void Player::setColor(Color color)
{
    m_color = color;
};
void Player::setMovementSpeed(float speed)
{
    m_movementSpeed = speed * GetFrameTime();
};
void Player::setScore(int score)
{
    m_score = score;
};
