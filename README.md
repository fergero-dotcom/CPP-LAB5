# Лабораторная работа 5: «Последний рубеж»

Консольная Tower Defense на C++17 без сторонних библиотек.

## Запуск
Откройте `CPP-LAB5.slnx` в Visual Studio и нажмите Ctrl+F5.

## Классы
- `Enemy`, `Goblin`, `Slime`, `Ent` — враги
- `Level`, `WaveGenerator`, `WaveQueue` — волны
- `Field` — активные враги (`shared_ptr`)
- `Tower` — атаки и выбор цели
- `Radar` — наблюдение через `weak_ptr`
- `Game` — ход игры
