#pragma once

#include "core/math/vector.hpp"

#include <memory>

class QImage;
class QPaintDevice;
class QRectF;
class QSvgRenderer;

namespace bevel
{

struct BAffineTransform;
struct BRenderBackend;

class BRenderTransaction;

class BRenderContext
{
    friend class BRenderTransaction;

public:
    BRenderContext(QPaintDevice& device);
    ~BRenderContext();

    void applyTransform(const BAffineTransform& transform);
    void drawImage(const QImage& image, BVec2 pivot = { 0.5f, 0.5f });
    void drawSvg(QSvgRenderer& graphic, QRectF bounds, BVec2 pivot = { 0.5f, 0.5f });

private:
    void saveState();
    void restoreState();

private:
    std::unique_ptr<BRenderBackend> m_backend;
};

class BRenderTransaction
{
public:
    BRenderTransaction(BRenderContext& context);
    BRenderTransaction(const BRenderTransaction&);
    BRenderTransaction(BRenderTransaction&&) noexcept;
    ~BRenderTransaction();

    BRenderTransaction& operator=(const BRenderTransaction&);
    BRenderTransaction& operator=(BRenderTransaction&&) noexcept;

    operator bool() const;

private:
    BRenderContext* m_context = nullptr;
};

} // namespace bevel
