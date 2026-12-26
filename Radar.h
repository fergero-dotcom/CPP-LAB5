#pragma once
#include "Enemy.h"
#include <memory>
#include <string>
#include <vector>

class Radar {
public:
    void track(const EnemyPtr& enemy);
    void printApproach(int zoneRadius) const;
    void reportLost();
private:
    struct Contact {
        std::string title;
        std::weak_ptr<Enemy> enemy;
    };
    std::vector<Contact> contacts_;
};
