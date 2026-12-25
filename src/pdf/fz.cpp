#include "fz.h"

#include <stdexcept>
#include <utility>

FzContext::FzContext() : m_ctx(fz_new_context(nullptr, nullptr, FZ_STORE_DEFAULT))
{
    if (!m_ctx)
        throw std::runtime_error("fz_new_context failed");

    fz_register_document_handlers(m_ctx);
}

FzContext::~FzContext()
{
    if (m_ctx)
        fz_drop_context(m_ctx);
}

FzContext::FzContext(FzContext &&other) noexcept : m_ctx(std::exchange(other.m_ctx, nullptr))
{
}

FzContext &FzContext::operator=(FzContext &&other) noexcept
{
    if (this != &other)
    {
        if (m_ctx)
            fz_drop_context(m_ctx);
        m_ctx = std::exchange(other.m_ctx, nullptr);
    }
    return *this;
}

FzDocument::FzDocument(FzContext &context, const std::string &path) : m_ctx(context.get())
{
    fz_try(m_ctx)
    {
        m_doc = fz_open_document(m_ctx, path.c_str());
        if (fz_needs_password(m_ctx, m_doc))
            fz_throw(m_ctx, FZ_ERROR_GENERIC, "password protected");
    }
    fz_catch(m_ctx)
    {
        if (m_doc)
        {
            fz_drop_document(m_ctx, m_doc);
            m_doc = nullptr;
        }
        throw std::runtime_error(fz_caught_message(m_ctx));
    }
}

FzDocument::~FzDocument()
{
    if (m_doc)
        fz_drop_document(m_ctx, m_doc);
}

int FzDocument::pageCount()
{
    int count = 0;
    fz_try(m_ctx)
    {
        count = fz_count_pages(m_ctx, m_doc);
    }
    fz_catch(m_ctx)
    {
        throw std::runtime_error(fz_caught_message(m_ctx));
    }
    return count;
}

FzDocument::FzDocument(FzDocument &&other) noexcept : m_ctx(other.m_ctx), m_doc(std::exchange(other.m_doc, nullptr))
{
}

FzDocument &FzDocument::operator=(FzDocument &&other) noexcept
{
    if (this != &other)
    {
        if (m_doc)
            fz_drop_document(m_ctx, m_doc);
        m_ctx = other.m_ctx;
        m_doc = std::exchange(other.m_doc, nullptr);
    }
    return *this;
}

FzPage::FzPage(FzContext &context, FzDocument &document, int pageNum) : m_ctx(context.get())
{
    fz_try(m_ctx)
    {
        m_page = fz_load_page(m_ctx, document.get(), pageNum);
    }
    fz_catch(m_ctx)
    {
        throw std::runtime_error(fz_caught_message(m_ctx));
    }
}

FzPage::~FzPage()
{
    if (m_page)
        fz_drop_page(m_ctx, m_page);
}

FzPage::FzPage(FzPage &&other) noexcept : m_ctx(other.m_ctx), m_page(std::exchange(other.m_page, nullptr))
{
}

FzPage &FzPage::operator=(FzPage &&other) noexcept
{
    if (this != &other)
    {
        if (m_page)
            fz_drop_page(m_ctx, m_page);
        m_ctx = other.m_ctx;
        m_page = std::exchange(other.m_page, nullptr);
    }
    return *this;
}

FzPixmap::FzPixmap(FzContext& context, fz_pixmap* pix) noexcept : m_ctx(context.get()), m_pix(pix)
{
}

FzPixmap::~FzPixmap()
{
    if (m_pix)
        fz_drop_pixmap(m_ctx, m_pix);
}

FzPixmap::FzPixmap(FzPixmap &&other) noexcept : m_ctx(other.m_ctx), m_pix(std::exchange(other.m_pix, nullptr))
{
}

FzPixmap &FzPixmap::operator=(FzPixmap &&other) noexcept
{
    if (this != &other)
    {
        if (m_pix)
            fz_drop_pixmap(m_ctx, m_pix);
        m_ctx = other.m_ctx;
        m_pix = std::exchange(other.m_pix, nullptr);
    }
    return *this;
}
