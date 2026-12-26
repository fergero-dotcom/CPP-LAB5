#include "Game.h"
#include <algorithm>
#include <iostream>
#include <stdexcept>

Game::Game(const Level& level) {
    const WaveGenerator generator;
    // Разбираем волны по порядку, затем с конца вставляем в начало очереди:
    // так первая волна окажется на фронте.
    std::vector<Wave> waves;
    for (const std::string& line : level.lines())
        waves.push_back(generator.generate(line));
    for (auto it = waves.rbegin(); it != waves.rend(); ++it)
        queue_.pushFront(std::move(*it));
}

void Game::releaseWave() {
    Wave wave = queue_.popFront();
    for (auto& enemy : wave) radar_.track(field_.add(std::move(enemy)));
    std::cout << "\n*** На дорогу выходит новая волна ***\n";
}

void Game::run() {
    std::cout << "=== Последний рубеж ===\n";
    for (int turn = 1; tower_.isStanding(); ++turn) {
        if (field_.empty()) {
            if (queue_.empty()) break;
            releaseWave();
        }
        std::cout << "\n===== Ход " << turn << " =====\n";

        tower_.takeDamage(field_.advance());
        radar_.reportLost();
        radar_.printApproach(Tower::ZoneRadius);
        if (!tower_.isStanding()) break;

        if (!field_.empty()) {
            if (!towerPhase()) {
                std::cout << "\nИгра прервана.\n";
                return;
            }
            field_.removeDead();
            radar_.reportLost();
        }
        printSummary();
    }
    std::cout << (tower_.isStanding() ? "\nПОБЕДА: все волны отбиты.\n"
                                      : "\nПОРАЖЕНИЕ: башня пала.\n");
}

// Возвращает false, если ввод закончился или игрок вышел.
bool Game::towerPhase() {
    int action = 0;
    if (!readNumber("1 - точечная, 2 - молния, 3 - огонь, 4 - удар по зоне, 0 - выход: ", 0, 4, action))
        return false;
    switch (action) {
    case 1: return pointAttack();
    case 2: tower_.elementAttack(field_, Element::Lightning); break;
    case 3: tower_.elementAttack(field_, Element::Fire); break;
    case 4: tower_.zoneAttack(field_); break;
    default: return false;
    }
    return true;
}

bool Game::pointAttack() {
    int choice = 0;
    if (!readNumber("Стратегия: 1 - ближайший, 2 - самый толстый, 3 - самый быстрый: ", 1, 3, choice))
        return false;
    const Strategy strategy = choice == 1 ? Strategy::Closest
                            : choice == 2 ? Strategy::Thickest : Strategy::Fastest;
    const EnemyPtr suggested = tower_.aim(field_, strategy);

    const auto& list = field_.enemies();
    for (std::size_t i = 0; i < list.size(); ++i) {
        const EnemyPtr e = field_.at(i);
        std::cout << "  " << i + 1 << ". " << e->title() << ", здоровье " << e->health()
                  << ", скорость " << e->speed() << ", дистанция " << e->distance()
                  << (e == suggested ? "  <- предложенная цель" : "") << "\n";
    }

    while (true) {
        int number = 0;
        if (!readNumber("Номер цели (0 - подтвердить предложенную): ", 0, 1000000, number))
            return false;
        try {
            if (number != 0) tower_.setTarget(field_.at(static_cast<std::size_t>(number - 1)));
            tower_.shoot();
            return true;
        } catch (const std::out_of_range& error) {
            std::cout << error.what() << "\n";
        }
    }
}

void Game::printSummary() const {
    int goblins = 0, slimes = 0, ents = 0, totalHealth = 0;
    std::cout << "--- Сводка ---\n";
    for (const EnemyPtr& e : field_.enemies()) {
        if (dynamic_cast<const Goblin*>(e.get())) ++goblins;
        else if (dynamic_cast<const Slime*>(e.get())) ++slimes;
        else ++ents;
        totalHealth += e->health();
        std::cout << e->title() << ": здоровье " << e->health() << "/" << e->maxHealth()
                  << ", дистанция " << e->distance()
                  << (tower_.isWeakened(e) ? ", ослаблен" : "") << "\n";
    }
    std::cout << "Гоблинов: " << goblins << ", слаймов: " << slimes << ", энтов: " << ents
              << ", суммарное здоровье: " << totalHealth << "\n"
              << "Волн в очереди: " << queue_.size()
              << ", здоровье башни: " << tower_.health() << "\n";
}

bool Game::readNumber(const std::string& prompt, int min, int max, int& value) const {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) return false;
        try {
            std::size_t used = 0;
            value = std::stoi(line, &used);
            if (used == line.size() && value >= min && value <= max) return true;
        } catch (const std::logic_error&) {
            // не число - спросим ещё раз
        }
        std::cout << "Неверный ввод.\n";
    }
}
