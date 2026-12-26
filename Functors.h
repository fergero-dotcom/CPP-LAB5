#pragma once
#include "Enemy.h"
#include <set>

// Отбор врагов в радиусе от башни (зонная атака и радар).
class InRadius {
public:
    explicit InRadius(int radius) : radius_(radius) {}
    bool operator()(const EnemyPtr& e) const { return e->distance() <= radius_; }
    int radius() const { return radius_; }
private:
    int radius_;
};

// Отбор уязвимых к стихии; помнит, кого эта стихия уже ослабила.
class ElementFilter {
public:
    explicit ElementFilter(Element element) : element_(element) {}
    bool operator()(const EnemyPtr& e) const { return e->isWeakTo(element_); }
    bool isWeakened(const EnemyPtr& e) const { return weakened_.count(e->id()) != 0; }
    void weaken(const EnemyPtr& e) { weakened_.insert(e->id()); }
private:
    Element element_;
    std::set<int> weakened_;
};

// Компараторы стратегий наведения.
struct CloserToTower {
    bool operator()(const EnemyPtr& a, const EnemyPtr& b) const { return a->distance() < b->distance(); }
};
struct Thicker {
    bool operator()(const EnemyPtr& a, const EnemyPtr& b) const { return a->health() > b->health(); }
};
struct Faster {
    bool operator()(const EnemyPtr& a, const EnemyPtr& b) const { return a->speed() > b->speed(); }
};

// Для очистки поля.
struct IsDead {
    bool operator()(const EnemyPtr& e) const { return !e->isAlive(); }
};
