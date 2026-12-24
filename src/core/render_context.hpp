#pragma once

#include <memory>

namespace bevel
{

struct BRenderBackend;

class BRenderContext
{
public:
    BRenderContext();

private:
    std::unique_ptr<BRenderBackend> m_backend;
};

} // namespace bevel
