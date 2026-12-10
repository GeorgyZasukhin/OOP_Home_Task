# Лабораторна робота №6

**Варіант 9. Архів наукових статей**

`Publication` зберігає DOI, назву, автора, рік та обсяг публікації.
В архіві разом зберігаються журнальні статті, доповіді конференцій і
препринти. Демонстраційна програма друкує картки, показує поля похідних
класів і відбирає публікації за роком.
[Схема ієрархії та обґрунтування](docs/hierarchy.md).

## Збирання та запуск

Команди для каталогу `Lab6` з CMake 3.20+ і Clang або GCC із підтримкою C++17.

```sh
cmake -S . -B build-sanitized -DENABLE_SANITIZERS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build-sanitized
ctest --test-dir build-sanitized --output-on-failure
./build-sanitized/Lab6
```

## Експерименти

`experiments/diamond.cpp` і `experiments/lifetime.cpp` збираються окремо.
Команди нижче використовують Clang.

```sh
mkdir -p build-experiments
clang++ -std=c++17 experiments/diamond.cpp -o build-experiments/diamond
./build-experiments/diamond

clang++ -std=c++17 -DNONVIRTUAL_DIAMOND experiments/diamond.cpp \
  -o build-experiments/diamond-nonvirtual
./build-experiments/diamond-nonvirtual

clang++ -std=c++17 -fsyntax-only -DNONVIRTUAL_DIAMOND -DCHECK_AMBIGUITY \
  experiments/diamond.cpp
```

Остання команда відтворює дві навмисні помилки компіляції для ромба
з двома підоб’єктами бази.

```sh
clang++ -std=c++17 -g -fsized-deallocation -fno-omit-frame-pointer \
  -fsanitize=address,undefined experiments/lifetime.cpp \
  -o build-experiments/lifetime
./build-experiments/lifetime
./build-experiments/lifetime slice

clang++ -std=c++17 -g -fsized-deallocation -fno-omit-frame-pointer \
  -fsanitize=address,undefined -DNONVIRTUAL_DESTRUCTOR experiments/lifetime.cpp \
  -o build-experiments/lifetime-nonvirtual
./build-experiments/lifetime-nonvirtual
```

Останній запуск демонструє невизначену поведінку при видаленні похідного
об’єкта через вказівник на базу без віртуального деструктора.
