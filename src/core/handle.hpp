#pragma once

#include <utility>

namespace bevel
{

class BHandle
{
public:
    BHandle();
    BHandle(size_t index, size_t generation);

    static BHandle null();

    bool operator==(const BHandle&) const = default;

    operator bool() const;
    bool valid() const;
    
    size_t index() const;
    size_t generation() const;

private:
    size_t m_index;
    size_t m_generation;
};

template<typename Entity>
class BEntityHandle
    : public BHandle
{
public:
    using BHandle::BHandle;
};

} // namespace bevel

template<>
struct std::hash<bevel::BHandle>
{
    size_t operator()(const bevel::BHandle&) const;
};

template<typename Entity>
struct std::hash<bevel::BEntityHandle<Entity>>
{
    size_t operator()(const bevel::BEntityHandle<Entity>& handle) const
    {
        return std::hash<bevel::BHandle>{}(handle);
    }
};
