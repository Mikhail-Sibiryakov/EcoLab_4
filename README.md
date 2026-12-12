# Лабораторная работа №4 — Binary Buddy System

Автор: Михаил Сибиряков, группа 24ТИДИ.

Задание №14: выделение памяти бинарной системой друзей. Реализация работает
в bare-metal Eco OS на AArch64 под QEMU Raspberry Pi 3B. После UnitTest
компонент используется как рабочий менеджер памяти шины Eco.

[Отчёт по работе](EcoLab4_Report.pdf).

## Структура проекта

`Eco.MemoryManager1Lab` — компонент памяти, `MySimpleEcoOS` — загрузка Eco OS
и клиент UnitTest. Основные исходники:

| Файл | Назначение |
| --- | --- |
| [CEcoMemoryManager1Lab.c](Eco.MemoryManager1Lab/SourceFiles/CEcoMemoryManager1Lab.c) | Инициализация арены, статистика и интерфейсы менеджера. |
| [CEcoMemoryAllocator1Lab.c](Eco.MemoryManager1Lab/SourceFiles/CEcoMemoryAllocator1Lab.c) | Выделение, деление и слияние блоков, `Realloc` и операции с данными. |
| [CEcoMemoryManager1LabFactory.c](Eco.MemoryManager1Lab/SourceFiles/CEcoMemoryManager1LabFactory.c) | Создание компонента и обработка ошибок. |
| [MySimpleEcoOS.c](MySimpleEcoOS/SourceFiles/MySimpleEcoOS.c) | Запуск проверок, выбор рабочего менеджера и создание экрана. |
| [MemoryTests.c](MySimpleEcoOS/UnitTestFiles/SourceFiles/MemoryTests.c) | Проверки алгоритма, фабрики и подключения менеджера к шине. |

`HeaderFiles` содержит внутренние заголовки, `SharedFiles` — публичные
интерфейсы и идентификаторы, `AssemblyFiles` — файлы сборки.

## Запуск

В репозитории есть готовый образ [kernel8.img](kernel8.img). Для запуска
достаточно установленного `qemu-system-aarch64`:

```sh
./run.sh
```

В окне QEMU автоматически выполняется UnitTest. Для завершения закройте окно.

## Пересборка

Для пересборки исходников нужны Linux x86_64, Eco.Framework, AArch64 GCC и Make.
Укажите реальные пути к SDK и каталогу компилятора с подпапкой `bin`, затем
выполните из корня проекта:

```sh
export ECO_FRAMEWORK=/path/to/Eco.Framework
export ECO_TOOLCHAIN=/path/to/aarch64-toolchain

./build.sh build
./run.sh
```

Сборка обновляет готовый `kernel8.img` в корне проекта.

## Результат

UnitTest проверяет разбиение и слияние блоков, исчерпание и восстановление
памяти, сохранение данных при `Realloc`, ошибки параметров фабрики и выбор
рабочего аллокатора шины. Результат запуска в QEMU: **14 PASS, 0 FAIL**.

![Результаты UnitTest в QEMU](evidence.png)
