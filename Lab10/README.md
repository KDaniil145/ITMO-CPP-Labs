# 10 · База данных в памяти

Программа хранит пары «ключ — значение» в памяти процесса. Она читает по одной команде на строку и поддерживает часть команд Valkey. После завершения сеанса данные исчезают.

## Сборка и запуск

Выполните из `Lab10` с CMake 3.24+ и компилятором C++23.

```sh
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
./build/bin/data_base --maxmemory 64mb
```

Параметр `--maxmemory` задаёт лимит памяти. Поддерживаются суффиксы `b`, `kb`, `mb` и `gb`. Для запуска без явного лимита опустите параметр.

## Пример сеанса

Введите команды в указанном порядке.

```text
SET city Pskov
GET city
STRLEN city
EXIT
```

Ответ программы

```text
OK
"Pskov"
(integer) 5
```

## Поддерживаемые операции

| Данные | Примеры команд |
|---|---|
| Ключи и память | `TYPE`, `DEL`, `EXISTS`, `KEYS`, `DBSIZE`, `MEMORY` |
| Строки и срок жизни | `SET`, `GET`, `APPEND`, `STRLEN`, `EXPIRE`, `TTL` |
| Списки | `LPUSH`, `RPUSH`, `LPOP`, `LRANGE`, `LINDEX` |
| Множества | `SADD`, `SREM`, `SUNION`, `SINTER`, `SDIFF` |
| Геоданные | `GEOADD`, `GEOPOS`, `GEODIST`, `GEOSEARCH` |

[DataBase.cpp](lib/DataBase.cpp) регистрирует команды, [Commands.cpp](lib/Commands.cpp) реализует их обработчики, а [InOutInterface.cpp](lib/InOutInterface.cpp) разбирает ввод и форматирует ответы. Дополнительные примеры запросов собраны в [тестах](tests/CommandsTests.cpp).
