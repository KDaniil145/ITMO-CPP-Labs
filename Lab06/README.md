# 06 · Циклический буфер

Контейнер `circular_buffer<T, Extendable, Allocator>` хранит элементы в кольце и поддерживает вставку и удаление с обоих концов. Режим заполненного буфера задаёт второй параметр шаблона.

| Режим | Что происходит при `push_back` в заполненный буфер |
|---|---|
| `circular_buffer<int>` | Новый элемент занимает место самого старого, начало сдвигается |
| `circular_buffer<int, true>` | Контейнер выделяет больше памяти и сохраняет прежние элементы |

## Пример

```cpp
#include "lib/circular_buffer.h"
#include <cassert>

int main() {
    circular_buffer<int> values(3);
    for (int n = 1; n <= 4; ++n) {
        values.push_back(n);
    }
    assert(values.size() == 3);
    assert(values.front() == 2);
    assert(values.back() == 4);
}
```

После четырёх вставок обход даёт последовательность `2, 3, 4`. [Итераторы](lib/iterators.h) учитывают переход через конец массива. [Контейнер](lib/circular_buffer.h) управляет временем жизни элементов через `std::allocator_traits`.

## Сборка и тесты

Выполните из `Lab06` с CMake 3.24+ и компилятором C++23.

```sh
cmake -S . -B build -G Ninja -DRUN_EXT_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

[Тесты](tests/) проверяют оба режима, прямые и обратные итераторы, работу с аллокатором и типами без конструктора по умолчанию. В демонстрационной программе создаётся пустой буфер без вывода в консоль.
