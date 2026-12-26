#include "Radar.h"
#include "Functors.h"
#include <algorithm>
#include <iostream>

void Radar::track(const EnemyPtr& enemy) {
    contacts_.push_back({enemy->title(), enemy});
}

void Radar::printApproach(int zoneRadius) const {
    const InRadius inZone(zoneRadius);
    std::cout << "--- Радар ---\n";
    for (const Contact& c : contacts_) {
        const EnemyPtr e = c.enemy.lock();
        if (!e || !e->isAlive()) {
            std::cout << c.title << ": цель потеряна\n";
            continue;
        }
        std::cout << c.title << ": до башни " << e->distance()
                  << (inZone(e) ? " (в зоне поражения)" : "") << "\n";
    }
}

void Radar::reportLost() {
    const auto lost = [](const Contact& c) {
        const EnemyPtr e = c.enemy.lock();
        const bool gone = !e || !e->isAlive();
        if (gone) std::cout << "Радар: " << c.title << " — цель потеряна\n";
        return gone;
    };
    contacts_.erase(std::remove_if(contacts_.begin(), contacts_.end(), lost), contacts_.end());
}
