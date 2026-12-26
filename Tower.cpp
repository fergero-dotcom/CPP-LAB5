#include "Tower.h"
#include <algorithm>
#include <functional>
#include <iostream>

namespace {
// Треть максимального здоровья.
int third(const EnemyPtr& e) { return std::max(1, e->maxHealth() / 3); }
}

void Tower::takeDamage(int amount) {
    health_ = std::max(0, health_ - amount);
}

EnemyPtr Tower::aim(const Field& field, Strategy strategy) {
    std::vector<EnemyPtr> candidates = field.enemies();
    if (candidates.empty()) return nullptr;
    switch (strategy) {
    case Strategy::Closest: std::sort(candidates.begin(), candidates.end(), CloserToTower()); break;
    case Strategy::Thickest: std::sort(candidates.begin(), candidates.end(), Thicker()); break;
    case Strategy::Fastest: std::sort(candidates.begin(), candidates.end(), Faster()); break;
    }
    target_ = candidates.front();
    return target_;
}

void Tower::shoot() {
    if (!target_) return;
    target_->kill();
    std::cout << "Точечный выстрел: " << target_->title() << " уничтожен.\n";
    target_.reset();
}

void Tower::zoneAttack(Field& field) {
    const InRadius inZone(ZoneRadius);
    const auto& list = field.enemies();
    int hits = 0;
    for (auto it = std::find_if(list.begin(), list.end(), inZone); it != list.end();
         it = std::find_if(it + 1, list.end(), inZone)) {
        (*it)->takeDamage(third(*it));
        std::cout << "Зонный удар задел: " << (*it)->title() << ".\n";
        ++hits;
    }
    if (hits == 0) std::cout << "В радиусе " << inZone.radius() << " никого нет.\n";
}

void Tower::elementAttack(Field& field, Element element) {
    ElementFilter& filter = element == Element::Lightning ? lightning_ : fire_;
    const auto& list = field.enemies();
    const auto count = std::count_if(list.begin(), list.end(), std::cref(filter));
    std::cout << "Уязвимых целей: " << count << ".\n";

    std::for_each(list.begin(), list.end(), [&filter](const EnemyPtr& e) {
        if (!filter(e)) return;
        if (filter.isWeakened(e)) {
            e->kill();
            std::cout << e->title() << " добит повторным ударом стихии.\n";
        } else {
            e->takeDamage(third(e));
            filter.weaken(e);
            std::cout << e->title() << " ослаблен.\n";
        }
    });
}
