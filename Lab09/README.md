# 09 · Планировщик задач и TravelApp

`TTaskScheduler` хранит задачи и зависимости между ними. Результат одной задачи можно передать следующей через `TFuture`. Планировщик вычисляет необходимые значения при запросе результата или при вызове `executeAll()`.

## Пример зависимости

```cpp
#include <cassert>
#include <utility>
#include "lib/TTaskScheduler.h"

int main() {
    TTaskScheduler scheduler;
    auto first = scheduler.add([] { return 21; });
    auto twice = scheduler.add([](int x) { return 2 * x; },
                               first.getFutureResult<int>());
    assert(twice.getResultSync<int>() == 42);
}
```

[Планировщик](lib/TTaskScheduler.h) владеет задачами. [Модель задачи](lib/TaskModel.h) хранит функцию, аргументы и вычисленный результат. [Тесты](tests/scheduler_tests.cpp) охватывают передачу результатов по ссылке и перемещением, цепочки вычислений и циклы.

## Сборка и тесты

Выполните из `Lab09` с CMake 3.24+, Git и компилятором C++23. CMake загружает CPR, nlohmann/json и GoogleTest.

```sh
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
```

## Пример приложения

[TravelApp](lib/TravelApp.cpp) определяет местоположение по IP через 2ip. Полученные координаты используют две задачи — запрос погоды в Open-Meteo и поиск мест через Geoapify. Последняя задача объединяет ответы. Например, при осадках приложение предлагает музеи, рестораны и кафе.

Для запуска задайте переменные окружения `TWO_IP_KEY` и `GEOAPIFY_API_KEY` или введите свои ключи по запросу. Приложению нужен доступ к сети.

```sh
./build/bin/labwork9
```
