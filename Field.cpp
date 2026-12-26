#include "Field.h"
#include "Functors.h"
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>

EnemyPtr Field::add(std::unique_ptr<Enemy> enemy) {
    enemies_.push_back(std::move(enemy));
    return enemies_.back();
}

EnemyPtr Field::at(std::size_t index) const {
    if (index >= enemies_.size())
        throw std::out_of_range("враг номер " + std::to_string(index + 1) +
                                " не найден — цель потеряна из виду");
    return enemies_[index];
}

int Field::advance() {
    int total = 0;
    for (const EnemyPtr& e : enemies_) {
        e->advance();
        if (e->distance() == 0) {
            std::cout << e->title() << " дошёл до башни и наносит " << e->damage() << " урона.\n";
            total += e->damage();
            e->kill();
        }
    }
    removeDead();
    return total;
}

void Field::removeDead() {
    enemies_.erase(std::remove_if(enemies_.begin(), enemies_.end(), IsDead()), enemies_.end());
}
