#include "core/render_context.hpp"

#include <QPainter>

namespace bevel
{

struct BRenderBackend
{
    QPainter painter;
};

BRenderContext::BRenderContext()
    : m_backend(std::make_unique<BRenderBackend>())
{
}

} // namespace bevel
