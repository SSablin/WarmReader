#pragma once

#include <mupdf/fitz.h>

#include <string>

// RAII-обёртки над объектами MuPDF.
// Каждый fz_new_*/fz_open_* должен сразу попадать в один из таких типов.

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
