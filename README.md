# WarmReader

Читалка PDF на Qt 6 и MuPDF. Пока только каркас проекта.

## Стек

- **Qt 6** (CMake, `qt_add_executable`, Widgets)
- **MuPDF** — движок рендера (`<mupdf/fitz.h>`, `-lmupdf`)
- **QSettings** — последний файл и страница
- **SQLite (QtSql)** — позже, для библиотеки и аннотаций

## Зависимости

Debian/Ubuntu:

```sh
sudo apt install cmake g++ libqt6widgets6 qt6-base-dev libmupdf-dev ninja-build
```

Arch:

```sh
sudo pacman -S cmake gcc qt6-base mupdf ninja
```

Проверка, что MuPDF подхватился:

```sh
ls /usr/include/mupdf/fitz.h
pkg-config --libs mupdf 2>/dev/null || true
```

## Сборка

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/warmreader
```

Без Ninja — просто `cmake -S . -B build && cmake --build build`.

## Структура

```
CMakeLists.txt
src/
  main.cpp            # точка входа, QApplication
  mainwindow.h/.cpp   # QMainWindow: QScrollArea + QLabel, действие «Открыть»
  pdf/
    fz.h/.cpp         # RAII-обёртки FzContext, FzDocument
    renderer.h/.cpp   # renderPage: MuPDF → QImage (пока заглушка)
TODO.md               # что не хватает при чтении
```

## Milestone 0 — «открыть PDF и листать»

- [x] Каркас: CMake, окно, кнопка «Открыть» (заглушка)
- [ ] Диалог выбора файла и открытие через `FzDocument`
- [ ] Рендер страницы в `QLabel` (`renderPage`)
- [ ] Листание стрелками и колесом
- [ ] `QSettings`: `lastFile` и `lastPage` при закрытии

Правила по ходу (подробнее в плане):

1. `fz_context` не потокобезопасен — по одному контексту на поток.
2. Каждый `fz_new_*`/`fz_open_*` сразу оборачивается в RAII-тип.
3. `pix->samples` → `QImage` копируется построчно с учётом `pix->stride` и `pix->n`.
4. Никаких библиотек, аннотаций и OCR, пока не читается текущая книга.
