#include "Enemy.h"
#include <algorithm>
#include <utility>

namespace {
int nextId = 1;
}

Enemy::Enemy(std::string name, int speed, int damage)
    : id_(nextId++), name_(std::move(name)), speed_(speed), damage_(damage) {}

void Enemy::advance() {
    distance_ = std::max(0, distance_ - speed());
}

void Enemy::takeDamage(int amount) {
    health_ = std::max(0, health_ - amount);
}
