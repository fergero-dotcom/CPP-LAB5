#pragma once
#include "Enemy.h"
#include <memory>
#include <string>
#include <vector>

// Радар только наблюдает и не владеет врагами.
class Radar {
public:
    void track(const EnemyPtr& enemy);
    void printApproach(int zoneRadius) const;
    void reportLost();
private:
    struct Contact {
        std::string title;
        // Нужен именно weak_ptr: shared_ptr в радаре продлевал бы жизнь
        // убитому врагу, и радар не смог бы узнать, что цели больше нет.
        std::weak_ptr<Enemy> enemy;
    };
    std::vector<Contact> contacts_;
};
