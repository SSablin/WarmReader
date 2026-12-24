# WarmReader

A PDF reader built with Qt 6 and MuPDF.

## Stack

- **Qt 6** (CMake, `qt_add_executable`, Widgets)
- **MuPDF** as the rendering engine (`<mupdf/fitz.h>`, `-lmupdf`)
- **QSettings** for the last file and page
- **SQLite (QtSql)** later, for the library and annotations

## Dependencies

Debian/Ubuntu:

```sh
sudo apt install cmake g++ qt6-base-dev qt6-l10n-tools libmupdf-dev \
    libmujs-dev libgumbo-dev libopenjp2-7-dev libjbig2dec0-dev ninja-build
```

Arch:

```sh
sudo pacman -S cmake gcc qt6-base qt6-tools mupdf ninja
```

Check that MuPDF is found:

```sh
ls /usr/include/mupdf/fitz.h
pkg-config --libs mupdf 2>/dev/null || true
```

## Build

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/warmreader
```

Without Ninja — just `cmake -S . -B build && cmake --build build`.

## Translations

The UI language follows the system locale. Translation sources are in `translations/`:

- `warmreader.pot` — template
- `warmreader_ru.po` — Russian

CMake compiles every `translations/*.po` into `build/translations/*.qm` using `lrelease`.
After changing UI strings, update the template with `lupdate` or `xgettext`:

```sh
/usr/lib/qt6/bin/lupdate src -ts translations/warmreader_ru.po
/usr/lib/qt6/bin/lrelease translations/warmreader_ru.po -qm build/translations/warmreader_ru.qm
```

## Structure

```
CMakeLists.txt
src/
  main.cpp            # entry point, QApplication, translator loading
  mainwindow.h/.cpp   # QMainWindow: QScrollArea with all pages rendered
  pdf/
    fz.h/.cpp         # RAII wrappers: FzContext, FzDocument, FzPixmap
    renderer.h/.cpp   # renderPage: MuPDF → QImage
translations/
  warmreader.pot      # gettext template
  warmreader_ru.po    # Russian translation
TODO.md               # what is missing when reading
```

## Milestone 0 — "open PDF and flip pages"

- [x] Skeleton: CMake, window, Open action
- [x] File dialog and opening via `FzDocument`
- [x] Rendering pages to `QLabel` (`renderPage`)
- [x] All pages rendered in a scroll area
- [x] Russian UI translation (gettext PO)
- [ ] Flipping pages with arrows and wheel (single-page view)
- [ ] `QSettings`: `lastFile` and `lastPage` on close

Rules to follow (see the plan for details):

1. `fz_context` is not thread-safe — one context per thread.
2. Every `fz_new_*`/`fz_open_*` result is wrapped in an RAII type immediately.
3. `pix->samples` → `QImage` is copied row by row respecting `pix->stride` and `pix->n`.
4. No library, annotations or OCR until the current book is readable.
