#pragma once

#include <array>

namespace bevel
{

struct BHasher
{
    size_t h = 0;

    constexpr operator size_t() const
    {
        return h;
    }

    static constexpr void hashCombine(size_t& hash, size_t with)
    {
        hash ^= with + 0x9e3779b97f4a7c15ULL + (hash << 6) + (hash >> 2);
    }

    constexpr BHasher& combine(size_t with)
    {
        hashCombine(h, with);
        return *this;
    }

    template<typename ty>
    constexpr BHasher& with(const ty& obj)
    {
        return combine(std::hash<ty>{}(obj));
    }

    template<typename Hash, typename ty>
    constexpr BHasher& withHash(const ty& obj)
    {
        return combine(Hash{}(obj));
    }
};

template<typename Hash = void>
struct BSTLHash
{
    template<typename ty, size_t n>
    size_t operator()(const std::array<ty, n>& a) const noexcept
    {
        BHasher h;

        for (size_t i = 0; i < n; ++i)
            h.withHash<Hash>(a[i]);

        return h;
    }

    template<typename ty>
    constexpr size_t operator()(const std::pair<ty, ty>& p) const noexcept
    {
        return BHasher().withHash<Hash>(p.first).withHash<Hash>(p.second);
    }
};

template<>
struct BSTLHash<void>
{
    template<typename ty, size_t n>
    size_t operator()(const std::array<ty, n>& a) const noexcept
    {
        BHasher h;

        for (size_t i = 0; i < n; ++i)
            h.with(a[i]);

        return h;
    }

    template<typename ty>
    constexpr size_t operator()(const std::pair<ty, ty>& p) const noexcept
    {
        return BHasher().with(p.first).with(p.second);
    }
};

} // namespace bevel
