#pragma once

#include "core/entity.hpp"

#include <memory>
#include <unordered_map>

namespace bevel
{

template<typename Entity>
class BEntityPool
{
public:
    template<typename... Args>
    BEntityHandle<Entity> add(Args&&... args)
    {
        auto ptr = std::make_unique<Entity>(std::forward<Args>(args)...);
        auto handle = ptr->handle();
        m_entities.emplace(handle, std::move(ptr));
        return handle;
    }

    bool remove(BEntityHandle<Entity> handle)
    {
        if (auto it = m_entities.find(handle); it != m_entities.end())
        {
            m_entities.erase(it);
            return true;
        }
        else
            return false;
    }

private:
    std::unordered_map<BEntityHandle<Entity>, std::unique_ptr<Entity>> m_entities;
};

} // namespace bevel
