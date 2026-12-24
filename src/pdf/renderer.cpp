#include "renderer.h"
#include "fz.h"

#include <mupdf/fitz/util.h>

#include <cstring>
#include <stdexcept>

QImage renderPage(FzContext& context, FzDocument& document, int pageNum, float zoom)
{
    fz_context* ctx = context.get();
    fz_document* doc = document.get();

    fz_pixmap* pix = nullptr;
    const fz_matrix ctm = fz_scale(zoom, zoom);

    fz_try(ctx) {
        pix = fz_new_pixmap_from_page_number(ctx, doc, pageNum, ctm, fz_device_rgb(ctx), 0);
    }
    fz_catch(ctx) {
        throw std::runtime_error(fz_caught_message(ctx));
    }

    FzPixmap owned(context, pix);

    QImage img(pix->w, pix->h, QImage::Format_RGB888);
    for (int y = 0; y < pix->h; ++y)
        std::memcpy(img.scanLine(y), pix->samples + y * pix->stride, size_t(pix->w) * 3);

    return img;
}
