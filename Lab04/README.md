# 04 · HamArc

HamArc объединяет файлы в архив `.haf` без сжатия. Для защиты данных от битовых ошибок программа добавляет к блокам проверочные биты по алгоритму Хэмминга.

## Сборка и первый архив

Выполните из `Lab04` с CMake 3.24+ и компилятором C++23.

```sh
cmake -S . -B build -G Ninja
cmake --build build
./build/bin/hamarc --create --file=build/demo.haf README.md CMakeLists.txt
./build/bin/hamarc --list --file=build/demo.haf
```

В списке должны появиться `README.md` и `CMakeLists.txt`. Для извлечения удобно перейти в пустую папку, чтобы результат не пересекался с исходными файлами.

```sh
mkdir build/extracted
cd build/extracted
../bin/hamarc --extract --file=../demo.haf
```

## Операции

| Параметр | Действие |
|---|---|
| `-c`, `--create` | Создать архив из перечисленных файлов |
| `-l`, `--list` | Показать содержимое |
| `-x`, `--extract` | Извлечь указанные файлы или весь архив |
| `-a`, `--append` | Добавить файл |
| `-d`, `--delete` | Удалить файл |
| `-A`, `--concatenate` | Объединить архивы |

Размер блока данных задаёт `--data-bytes`. По умолчанию блок содержит четыре байта. Разбор аргументов находится в [bin/main.cpp](bin/main.cpp), операции над архивом — в [archiver.cpp](lib/archiver.cpp), кодирование — в [hamming.cpp](lib/hamming.cpp).

## Проверка

Из `Lab04` выполните `ctest --test-dir build --output-on-failure`. [Интеграционный тест](tests/test_archiver.cpp) упаковывает два бинарных файла, извлекает их и побайтно сравнивает с оригиналами.
