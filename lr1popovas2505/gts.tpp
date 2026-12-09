#pragma once
#include <set>
#include <unordered_map>

template<typename Object, typename Param>
using Filter = bool (*)(const Object&, const Param&);

template<typename Object, typename Param>
std::set<int> findByFilter(const std::unordered_map<int, Object>& objects,
                           Filter<Object, Param> check, const Param& param) {
    std::set<int> found;
    for (const auto& [id, object] : objects) {
        if (check(object, param)) found.insert(id);
    }
    return found;
}
