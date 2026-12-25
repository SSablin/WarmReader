# TODO

Items "what is missing while reading" — pick them up one at a time.

## Milestone 0

- [x] Open a PDF via QFileDialog → `FzDocument`
- [x] `renderPage`: MuPDF → `QImage` (respect `stride` and `n`)
- [x] Show pages in `QLabel` via `QPixmap::fromImage`
- [x] Render all pages in a scroll area
- [x] Russian UI translation (gettext PO)
- [ ] Page flipping: arrows, PageUp/PageDown, mouse wheel (single-page view)
- [ ] `QSettings`: save/restore `lastFile`, `lastPage`
- [x] `FzPixmap` RAII wrapper

## Melistone 1
- [x] Render part of pages. Fox example first 10, and render other, while user scroll throught.

## Later

- [ ] Warm background / themes
- [ ] Cache of rendered pages
- [ ] Background rendering (`QThreadPool`, one MuPDF context per worker)
- [ ] Page thumbnails and library (SQLite)
