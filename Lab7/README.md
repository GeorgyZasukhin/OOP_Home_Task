# Лабораторна робота №7

**Варіант 9. Архів наукових статей**

Абстрактний клас `Publication` визначає опис, обсяг, кількість співавторів
і клонування. Журнальна стаття додає обсяги тексту та додатків. Тези
конференції переводять кількість знаків в авторські аркуші. Препринт
повертає обсяг, зазначений під час створення.

Архів володіє публікаціями через `std::unique_ptr<Publication>`. Він
друкує каталог, підсумовує обсяг, шукає запис із найбільшою кількістю
співавторів і фільтрує описи за предикатом. Для копіювання в клієнтському
коді `cloneOwned()` повертає розумний вказівник на результат `clone()`.

## Збирання та запуск

Команди для каталогу `Lab7` з CMake 3.20+ та компілятором із підтримкою C++17.

```sh
cmake -S . -B build-sanitized -DENABLE_SANITIZERS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build-sanitized
ctest --test-dir build-sanitized --output-on-failure
./build-sanitized/Lab7
```

У демонстраційному каталозі три публікації із сумарним обсягом 3,70
авторського аркуша. Дві з них мають співавторів.

## Досліди

`binding.cpp` показує виклики за посиланням і зрізання під час передавання
за значенням. Макрос `STATIC_BINDING` вимикає віртуальний виклик опису.

```sh
mkdir -p build-experiments
clang++ -std=c++17 experiments/binding.cpp -o build-experiments/binding
./build-experiments/binding
clang++ -std=c++17 -DSTATIC_BINDING experiments/binding.cpp \
  -o build-experiments/static-binding
./build-experiments/static-binding
```

Варіанти нижче мають навмисно завершитися помилкою компіляції.

```sh
clang++ -std=c++17 -Isrc -fsyntax-only -DABSTRACT_OBJECT experiments/compile_checks.cpp
clang++ -std=c++17 -Isrc -fsyntax-only -DABSTRACT_PARAMETER experiments/compile_checks.cpp
clang++ -std=c++17 -Isrc -fsyntax-only -DWRONG_OVERRIDE experiments/compile_checks.cpp
```

`lifetime.cpp` підраховує виклики деструктора похідного класу.

```sh
clang++ -std=c++17 -g -fsized-deallocation -fno-omit-frame-pointer \
  -fsanitize=address,undefined experiments/lifetime.cpp \
  -o build-experiments/lifetime
./build-experiments/lifetime

clang++ -std=c++17 -g -fsized-deallocation -fno-omit-frame-pointer \
  -fsanitize=address,undefined -DNONVIRTUAL_DESTRUCTOR \
  experiments/lifetime.cpp -o build-experiments/lifetime-nonvirtual
./build-experiments/lifetime-nonvirtual
```

Остання команда відтворює невизначену поведінку при видаленні похідного
об’єкта через вказівник на базу без віртуального деструктора.
