# STALKER (UKNC Pascal-to-C Port) / Сталкер (порт с Паскаля для УКНЦ на C)

[English](#english) | [Русский](#русский)

---

## English

A C port of the game **STALKER**, originally reconstructed in Pascal in [`nzeemin/uknc-various` (`STALK-PASCAL`)](https://github.com/nzeemin/uknc-various/tree/master/STALK-PASCAL), targeting **MS-DOS** and **Linux** with built-in **Russian and English** language selection.

### Features

- Ported from the reconstructed Pascal source of the game *STALKER* (`STALK-PASCAL`) to C.
- Runs on **MS-DOS** and **Linux**.
- Supports switching between **Russian** and **English** text/localization.

### Project Structure

```text
.
├── src/          # C source files and localization tables (EN / RU)
├── Makefile      # Linux build (GCC)
├── build.bat     # MS-DOS build (Borland Turbo C++ 3.01)
└── README.md
```

### Building

#### Linux

Requires GCC and `make`.

```sh
make              # builds ./stalker
make clean        # remove the binary and object files
```

Run the game with `./stalker`.

#### MS-DOS

Requires **Borland Turbo C++ 3.01** with `TCC.EXE` on the `PATH` (real DOS or DOSBox).

```bat
build.bat
```

This builds `STALKER.EXE` (large memory model). Run it with `STALKER`.

---

## Русский

Порт на C игры **СТАЛКЕР**, исходник которой был восстановлен на Паскале в [`nzeemin/uknc-various` (`STALK-PASCAL`)](https://github.com/nzeemin/uknc-various/tree/master/STALK-PASCAL). Работает в **MS-DOS** и **Linux**, есть выбор **русского и английского** языка.

### Возможности

- Перенос восстановленного исходника игры *СТАЛКЕР* (`STALK-PASCAL`) с Паскаля на C.
- Работает в **MS-DOS** и **Linux**.
- Переключение текста между **русским** и **английским** языком.

### Структура проекта

```text
.
├── src/          # Исходники на C и таблицы локализации (EN / RU)
├── Makefile      # Сборка для Linux (GCC)
├── build.bat     # Сборка для MS-DOS (Borland Turbo C++ 3.01)
└── README.md
```

### Сборка

#### Linux

Нужны GCC и `make`.

```sh
make              # собирает ./stalker
make clean        # удалить исполняемый и объектные файлы
```

Запуск: `./stalker`.

#### MS-DOS

Нужен **Borland Turbo C++ 3.01**, `TCC.EXE` должен быть в `PATH` (настоящий DOS или DOSBox).

```bat
build.bat
```

Собирается `STALKER.EXE` (модель памяти large). Запуск: `STALKER`.
