#pragma once

#include <mupdf/fitz.h>

#include <string>

// RAII wrappers around MuPDF objects.
// Every fz_new_*/fz_open_* result must be wrapped in one of these types immediately.

class FzContext
{
public:
    FzContext();
    ~FzContext();

    FzContext(const FzContext&) = delete;
    FzContext& operator=(const FzContext&) = delete;

    FzContext(FzContext&& other) noexcept;
    FzContext& operator=(FzContext&& other) noexcept;

    fz_context* get() const noexcept { return m_ctx; }

private:
    fz_context* m_ctx = nullptr;
};

class FzDocument
{
public:
    FzDocument(FzContext& context, const std::string& path);
    ~FzDocument();

    FzDocument(const FzDocument&) = delete;
    FzDocument& operator=(const FzDocument&) = delete;

    FzDocument(FzDocument&& other) noexcept;
    FzDocument& operator=(FzDocument&& other) noexcept;

    fz_document* get() const noexcept { return m_doc; }
    int pageCount();

private:
    fz_context* m_ctx = nullptr;
    fz_document* m_doc = nullptr;
};

class FzPixmap
{
public:
    FzPixmap(FzContext& context, fz_pixmap* pix) noexcept;
    ~FzPixmap();

    FzPixmap(const FzPixmap&) = delete;
    FzPixmap& operator=(const FzPixmap&) = delete;

    FzPixmap(FzPixmap&& other) noexcept;
    FzPixmap& operator=(FzPixmap&& other) noexcept;

    fz_pixmap* get() const noexcept { return m_pix; }

private:
    fz_context* m_ctx = nullptr;
    fz_pixmap* m_pix = nullptr;
};
