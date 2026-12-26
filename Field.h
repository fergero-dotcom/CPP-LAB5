#pragma once
#include "Enemy.h"
#include <memory>
#include <vector>

// Активные враги: динамический массив с разделяемым владением.
class Field {
public:
    EnemyPtr add(std::unique_ptr<Enemy> enemy);
    // Единственный доступ по индексу, с проверкой границ.
    EnemyPtr at(std::size_t index) const;
    const std::vector<EnemyPtr>& enemies() const { return enemies_; }
    bool empty() const { return enemies_.empty(); }
    // Двигает врагов и возвращает суммарный урон по башне.
    int advance();
    void removeDead();
private:
    std::vector<EnemyPtr> enemies_;
};
