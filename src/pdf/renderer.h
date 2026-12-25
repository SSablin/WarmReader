#pragma once

#include <QImage>

#include "fz.h"

// Render a PDF page to QImage.
// pageNum is 0-based, zoom is scale (1.0 = 72 dpi).
QImage renderPage(FzContext& context, FzDocument& document, int pageNum, float zoom);

// Pixel size of a PDF page without rendering it.
QSize pageSize(FzContext& context, FzDocument& document, int pageNum, float zoom);
