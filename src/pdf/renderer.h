#pragma once

#include <QImage>

#include "fz.h"

// Рендер страницы PDF в QImage.
// pageNum — 0-индексный, zoom — масштаб (1.0 = 72 dpi).
QImage renderPage(fz_context* ctx, fz_document* doc, int pageNum, float zoom);
