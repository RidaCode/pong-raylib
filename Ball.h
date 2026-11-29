#pragma once
#include <raylib.h>
#include <raymath.h>

class Ball {

  public:
    Ball() = default;

    Ball(Color color, Vector2 pos, Vector2 vel, float radius) :
        m_color {color},
        m_pos {pos},
        m_vel {vel},
        m_radius {radius}
    {
    }

    void draw()
    {
        DrawCircleV(getPosition(), getRadius(), getColor());
    }

    void reflectOnPlayer(const Rectangle& player);

    void reflectOnWall(const float gameWindowHeight)
    {
        if (this->m_pos.y < 0.0f) {
            this->m_vel.y = -this->m_vel.y;
        }

        if (this->m_pos.y > gameWindowHeight) {
            this->m_vel.y = -this->m_vel.y;
        }
    }

    void move()
    {
        // Ball Movement
        this->m_pos = Vector2Add(
            this->m_pos, Vector2Scale(this->m_vel, GetFrameTime())
        );
    }

    // Getters
    Color getColor() const
    {
        return m_color;
    }

    Vector2 getPosition() const
    {
        return m_pos;
    }

    Vector2 getVelocity() const
    {
        return m_vel;
    }

    float getRadius() const
    {
        return m_radius;
    }

    // Setters
    void setColor(Color color)
    {
        m_color = color;
    }

    void setPosition(const Vector2& pos)
    {
        m_pos = pos;
    }

    void setVelocity(Vector2& velocity)
    {
        m_vel = velocity;
    }

    void setRadius(float radius)
    {
        m_radius = radius;
    }

  private:
    Color m_color {WHITE};
    Vector2 m_pos {0, 0};
    Vector2 m_vel {0, 0};
    float m_radius {20.0f};
    // Forward Declartions Funcs
};
