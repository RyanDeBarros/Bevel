#pragma once

#include "core/gc/entity.hpp"

#include <concepts>
#include <memory>
#include <unordered_map>

namespace bevel
{

template<typename Entity>
class BEntityPool
{
public:
    template<std::derived_from<Entity> EntityClass, typename... Args>
    std::pair<BEntityHandle<Entity>, EntityClass*> add(Args&&... args)
    {
        auto ptr = std::make_unique<EntityClass>(std::forward<Args>(args)...);
        EntityClass* raw = ptr.get();
        auto handle = ptr->handle();
        m_entities.emplace(handle, std::move(ptr));
        return { handle, raw };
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
