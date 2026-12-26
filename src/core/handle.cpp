#include "core/handle.hpp"

#include "util/hash.hpp"

namespace bevel
{

BHandle::BHandle()
    : m_index(0)
    , m_generation(0)
{
}

BHandle::BHandle(size_t index, size_t generation)
    : m_index(index)
    , m_generation(generation)
{
}

BHandle BHandle::null()
{
    return BHandle();
}

BHandle::operator bool() const
{
    return valid();
}

bool BHandle::valid() const
{
    return m_generation > 0;
}

size_t BHandle::index() const
{
    return m_index;
}

size_t BHandle::generation() const
{
    return m_generation;
}

} // namespace bevel

size_t std::hash<bevel::BHandle>::operator()(const bevel::BHandle& h) const
{
    return bevel::BHasher().with(h.index()).with(h.generation());
}
