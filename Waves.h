#pragma once
#include "Enemy.h"
#include <initializer_list>
#include <list>
#include <memory>
#include <string>
#include <vector>

using Wave = std::vector<std::unique_ptr<Enemy>>;

class Level {
public:
    Level(std::initializer_list<std::initializer_list<std::string>> waves);
    const std::vector<std::string>& lines() const { return lines_; }
private:
    std::vector<std::string> lines_;
};

class WaveGenerator {
public:
    Wave generate(const std::string& line) const;
private:
    std::unique_ptr<Enemy> parseEnemy(const std::string& text) const;
};

class WaveQueue {
public:
    void pushFront(Wave wave) { waves_.push_front(std::move(wave)); }
    Wave popFront();
    bool empty() const { return waves_.empty(); }
    std::size_t size() const { return waves_.size(); }
private:
    std::list<Wave> waves_;
};
