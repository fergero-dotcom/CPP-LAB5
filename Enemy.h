#pragma once
#include <memory>
#include <string>

enum class Element { Lightning, Fire };

// Базовый класс: всё общее поведение врагов.
class Enemy {
public:
    static constexpr int StartDistance = 20;

    Enemy(std::string name, int speed, int damage);
    virtual ~Enemy() = default;

    int id() const { return id_; }
    const std::string& name() const { return name_; }
    std::string title() const { return name_ + " #" + std::to_string(id_); }
    int health() const { return health_; }
    int maxHealth() const { return maxHealth_; }
    int damage() const { return damage_; }
    int distance() const { return distance_; }
    bool isAlive() const { return health_ > 0; }
    bool isWounded() const { return health_ < maxHealth_; }

    // Текущая скорость с учётом ранения.
    int speed() const { return isWounded() ? woundedSpeed(speed_) : speed_; }

    virtual bool isWeakTo(Element) const { return false; }

    void advance();
    void takeDamage(int amount);
    void kill() { health_ = 0; }

private:
    virtual int woundedSpeed(int base) const = 0;

    int id_;
    std::string name_;
    int maxHealth_ = 3;
    int health_ = 3;
    int speed_;
    int damage_;
    int distance_ = StartDistance;
};

using EnemyPtr = std::shared_ptr<Enemy>;

class Goblin : public Enemy {
public:
    Goblin(int speed, int damage) : Enemy("Гоблин", speed, damage) {}
private:
    int woundedSpeed(int base) const override { return base; }
};

class Slime : public Enemy {
public:
    Slime(int speed, int damage) : Enemy("Слайм", speed, damage) {}
    bool isWeakTo(Element e) const override { return e == Element::Lightning; }
private:
    // Вдвое медленнее, но не меньше 1, чтобы враг не застрял на месте.
    int woundedSpeed(int base) const override { return base > 1 ? base / 2 : 1; }
};

class Ent : public Enemy {
public:
    Ent(int speed, int damage) : Enemy("Энт", speed, damage) {}
    bool isWeakTo(Element e) const override { return e == Element::Fire; }
private:
    int woundedSpeed(int base) const override { return base * 2; }
};
