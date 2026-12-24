#include "renderer.h"

#include <stdexcept>

QImage renderPage(fz_context* ctx, fz_document* doc, int pageNum, float zoom)
{
    (void)ctx;
    (void)doc;
    (void)pageNum;
    (void)zoom;

    // TODO(милстоун 0): fz_load_page → fz_new_pixmap_with_bbox →
    // fz_new_draw_device/fz_run_page → копирование pix->samples в QImage
    // с учётом pix->stride и pix->n (см. план, ловушка №4).
    throw std::runtime_error("renderPage: not implemented");
}
