#include "Waves.h"
#include <algorithm>
#include <iterator>
#include <numeric>
#include <stdexcept>

Level::Level(std::initializer_list<std::initializer_list<std::string>> waves) {
    std::transform(waves.begin(), waves.end(), std::back_inserter(lines_),
        [](std::initializer_list<std::string> wave) {
            return std::accumulate(wave.begin(), wave.end(), std::string(),
                [](const std::string& line, const std::string& enemy) {
                    return line.empty() ? enemy : line + ";" + enemy;
                });
        });
}

Wave WaveGenerator::generate(const std::string& line) const {
    Wave wave;
    std::size_t start = 0;
    while (start < line.size()) {
        std::size_t end = line.find(';', start);
        if (end == std::string::npos) end = line.size();
        wave.push_back(parseEnemy(line.substr(start, end - start)));
        start = end + 1;
    }
    return wave;
}

// Формат: имя:<скорость>spd:<урон>dmg
std::unique_ptr<Enemy> WaveGenerator::parseEnemy(const std::string& text) const {
    const std::size_t first = text.find(':');
    const std::size_t spd = text.find("spd:", first);
    const std::size_t dmg = text.find("dmg", spd);
    if (first == std::string::npos || spd == std::string::npos || dmg == std::string::npos)
        throw std::invalid_argument("неверное описание врага: " + text);

    const std::string name = text.substr(0, first);
    const int speed = std::stoi(text.substr(first + 1, spd - first - 1));
    const int damage = std::stoi(text.substr(spd + 4, dmg - spd - 4));

    if (name == "goblin") return std::make_unique<Goblin>(speed, damage);
    if (name == "slime") return std::make_unique<Slime>(speed, damage);
    if (name == "ent") return std::make_unique<Ent>(speed, damage);
    throw std::invalid_argument("неизвестный род врага: " + name);
}

Wave WaveQueue::popFront() {
    if (waves_.empty()) throw std::out_of_range("очередь волн пуста");
    Wave wave = std::move(waves_.front());
    waves_.pop_front();
    return wave;
}
