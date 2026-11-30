# Лабораторна робота №5

Варіант №9. Архів наукових статей та обсяг в авторських аркушах.
Стандарт C++17. Фігурні дужки на окремому рядку, відступ 4 пробіли.

## Запуск

Відкрий `Lab5.xcodeproj`, вибери схему `Lab5` і натисни **⌘R**.
У навігаторі є група `tests` для перегляду. Тести мають власний
`main()` і запускаються окремою ціллю CMake.

```sh
cd "/Users/egor/SmartGit/OOP_Home_Task/Lab5"
cmake -S . -B build-sanitized -DENABLE_SANITIZERS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build-sanitized
ctest --test-dir build-sanitized --output-on-failure
(cd build-sanitized && ./Lab5)
```

Демо створює `catalog.txt` у поточній робочій папці. За командами
вище це `build-sanitized`. Очікувані рядки: `Vector: 5, set: 4`,
`Total author sheets: 5.85`, `All fields equal: true`.
Фактичні результати збережені в `docs`. Сторонній заголовок
`third_party/doctest.h` є частиною doctest 2.4.11.

## Здача

Створи гілку `lab05-operators` у SmartGit, зроби Commit і Push файлів
Lab5. Додай у розділ Git звіту посилання на гілку й хеш коміту.
Здай Word-файл і посилання на код.
