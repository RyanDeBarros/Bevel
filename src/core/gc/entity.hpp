#pragma once

#include "core/gc/handle.hpp"

#include <mutex>
#include <stack>
#include <stdexcept>
#include <vector>

namespace bevel
{

template<typename Derived>
class BEntity
{
public:
    using BTypedHandleC = BEntityHandleC<Derived>;
    using BTypedHandle = BEntityHandle<Derived>;

    BEntity()
        : m_handle(newHandle(this))
    {
    }

    BEntity(const BEntity&) = delete;

    BEntity(BEntity&& o) noexcept
        : m_handle(o.m_handle)
    {
        o.m_handle = BTypedHandle{};

        std::lock_guard lock(s_mutex);
        if (existsUnsafe(m_handle))
            s_lut[m_handle.index()] = static_cast<Derived*>(this);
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

    BEntity& operator=(const BEntity&) = delete;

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
            o.m_handle = BTypedHandle{};

            if (existsUnsafe(m_handle))
                s_lut[m_handle.index()] = static_cast<Derived*>(this);
        }
    }

    BTypedHandleC handle() const
    {
        return m_handle;
    }

    BTypedHandle handle()
    {
        return m_handle;
    }

    static bool exists(BTypedHandleC handle)
    {
        std::lock_guard lock(s_mutex);
        return existsUnsafe(handle);
    }

    static const Derived* ptr(BTypedHandleC handle)
    {
        std::lock_guard lock(s_mutex);
        if (existsUnsafe(handle))
            return s_lut[handle.index()];
        else
            return nullptr;
    }

    static Derived* ptr(BTypedHandle handle)
    {
        std::lock_guard lock(s_mutex);
        if (existsUnsafe(handle))
            return s_lut[handle.index()];
        else
            return nullptr;
    }

    static const Derived& ref(BTypedHandleC handle)
    {
        if (auto* entity = ptr(handle))
            return *entity;
        else
            throw std::runtime_error("Handle does not exist");
    }

    static Derived& ref(BTypedHandle handle)
    {
        if (auto* entity = ptr(handle))
            return *entity;
        else
            throw std::runtime_error("Handle does not exist");
    }

private:
    static bool existsUnsafe(BTypedHandleC handle)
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
