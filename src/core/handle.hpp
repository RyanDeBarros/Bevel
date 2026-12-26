#pragma once

namespace bevel
{

class BHandle
{
public:
    BHandle();
    BHandle(size_t index, size_t generation);

    static BHandle null();

    operator bool() const;
    bool valid() const;
    
    size_t index() const;
    size_t generation() const;

private:
    size_t m_index;
    size_t m_generation;
};

} // namespace bevel
