#pragma once
#include "Field.h"
#include "Functors.h"

enum class Strategy { Closest, Thickest, Fastest };

class Tower {
public:
    static constexpr int ZoneRadius = 4;

    int health() const { return health_; }
    bool isStanding() const { return health_ > 0; }
    void takeDamage(int amount);

    // Предлагает цель по стратегии и запоминает ссылку на неё.
    EnemyPtr aim(const Field& field, Strategy strategy);
    void setTarget(EnemyPtr target) { target_ = std::move(target); }
    void shoot();

    void zoneAttack(Field& field);
    void elementAttack(Field& field, Element element);
    bool isWeakened(const EnemyPtr& e) const { return lightning_.isWeakened(e) || fire_.isWeakened(e); }

private:
    int health_ = 10;
    EnemyPtr target_;
    ElementFilter lightning_{Element::Lightning};
    ElementFilter fire_{Element::Fire};
};
