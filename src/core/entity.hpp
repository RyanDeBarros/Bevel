#pragma once

#include "core/handle.hpp"

#include <mutex>
#include <stack>
#include <stdexcept>
#include <vector>

namespace bevel
{

template<typename Entity>
class BEntityHandle
    : public BHandle
{
public:
    using BHandle::BHandle;
};

template<typename Derived>
class BEntity
{
public:
    using BTypedHandle = BEntityHandle<Derived>;

    BEntity()
        : m_handle(newHandle(this))
    {
    }

    BEntity(const BEntity&)
        : m_handle(newHandle(this))
    {
    }

    BEntity(BEntity&& o) noexcept
        : m_handle(o.m_handle)
    {
        o.m_handle = BTypedHandle::null();

        std::lock_guard lock(s_mutex);
        if (existsUnsafe(m_handle))
            s_lut[m_handle.index()] = this;
    }

    ~BEntity()
    {
        std::lock_guard lock(s_mutex);
        if (existsUnsafe(m_handle))
        {
            s_lut[m_handle.index()] = nullptr;
            s_generations[m_handle.index()] = 0;
            s_freeSlots.push(m_handle);
        }
    }

    BEntity& operator=(const BEntity&)
    {
        return *this;
    }

    BEntity& operator=(BEntity&& o) noexcept
    {
        if (this != &o)
        {
            std::lock_guard lock(s_mutex);

            if (existsUnsafe(m_handle))
            {
                s_lut[m_handle.index()] = nullptr;
                s_generations[m_handle.index()] = 0;
                s_freeSlots.push(m_handle);
            }

            m_handle = o.m_handle;
            o.m_handle = BTypedHandle::null();

            if (existsUnsafe(m_handle))
                s_lut[m_handle.index()] = this;
        }
    }

    BTypedHandle handle() const
    {
        return m_handle;
    }

    static bool exists(BTypedHandle handle)
    {
        std::lock_guard lock(s_mutex);
        return existsUnsafe(handle);
    }

    static Derived* ptr(BTypedHandle handle)
    {
        std::lock_guard lock(s_mutex);
        if (existsUnsafe(handle))
            return s_lut[handle.index()];
        else
            return nullptr;
    }

    static Derived& ref(BTypedHandle handle)
    {
        if (auto* entity = ptr(handle))
            return *entity;
        else
            throw std::runtime_error("Handle does not exist");
    }

private:
    static bool existsUnsafe(BTypedHandle handle)
    {
        return handle.valid()
            && handle.index() < s_lut.size()
            && s_generations[handle.index()] == handle.generation();
    }

    static BTypedHandle newHandle(BEntity* with)
    {
        std::lock_guard lock(s_mutex);

        if (s_freeSlots.empty())
        {
            BTypedHandle handle(s_lut.size(), 1);
            s_lut.push_back(static_cast<Derived*>(with));
            s_generations.push_back(handle.generation());
            return handle;
        }
        else
        {
            BTypedHandle top = s_freeSlots.top();
            s_freeSlots.pop();
            BTypedHandle handle(top.index(), top.generation() + 1);
            s_lut[handle.index()] = static_cast<Derived*>(with);
            s_generations[handle.index()] = handle.generation();
            return handle;
        }
    }

private:
    inline static std::mutex s_mutex{};
    inline static std::vector<Derived*> s_lut{};
    inline static std::vector<size_t> s_generations{};
    inline static std::stack<BTypedHandle> s_freeSlots{};

    BTypedHandle m_handle;
};

} // namespace bevel

template<typename Entity>
struct std::hash<bevel::BEntityHandle<Entity>>
{
    size_t operator()(const bevel::BEntityHandle<Entity>& handle) const
    {
        return std::hash<bevel::BHandle>{}(handle);
    }
};
