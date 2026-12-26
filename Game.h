#pragma once
#include "Field.h"
#include "Radar.h"
#include "Tower.h"
#include "Waves.h"

// Главный цикл: фазы хода, команды игрока, сводки.
class Game {
public:
    explicit Game(const Level& level);
    void run();
private:
    void releaseWave();
    bool towerPhase();
    bool pointAttack();
    void printSummary() const;
    bool readNumber(const std::string& prompt, int min, int max, int& value) const;

    WaveQueue queue_;
    Field field_;
    Tower tower_;
    Radar radar_;
};
