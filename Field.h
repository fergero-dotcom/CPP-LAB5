#pragma once
#include "Enemy.h"
#include <memory>
#include <vector>

class Field {
public:
    EnemyPtr add(std::unique_ptr<Enemy> enemy);
    EnemyPtr at(std::size_t index) const;
    const std::vector<EnemyPtr>& enemies() const { return enemies_; }
    bool empty() const { return enemies_.empty(); }
    int advance();
    void removeDead();
private:
    std::vector<EnemyPtr> enemies_;
};
