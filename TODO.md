# TODO

Пункты «чего мне не хватает при чтении» — брать по одному.

## Milestone 0

- [ ] Открытие PDF через QFileDialog → `FzDocument`
- [ ] `renderPage`: MuPDF → `QImage` (учесть `stride` и `n`)
- [ ] Показ страницы в `QLabel` через `QPixmap::fromImage`
- [ ] Листание: стрелки, PageUp/PageDown, колесо мыши
- [ ] `QSettings`: сохранять/восстанавливать `lastFile`, `lastPage`
- [ ] `FzPage`, `FzPixmap` RAII-обёртки

## Потом

- [ ] Тёплый фон / темы
- [ ] Кэш отрендеренных страниц
- [ ] Фоновый рендер (`QThreadPool`, контекст MuPDF на воркер)
- [ ] Превью страниц и библиотека (SQLite)
