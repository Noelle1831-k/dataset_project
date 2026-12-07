#include "common.hpp"
using namespace std;
namespace engine {

bool Registry::add(const Asset& asset) {
    if (items.find(asset.id) != items.end()) return false;
    items[asset.id] = asset;
    return true;
}

const Asset* Registry::get(const std::string& id) const {
    auto it = items.find(id);
    return it == items.end() ? nullptr : &it->second;
}

Asset* Registry::mutable_get(const std::string& id) {
    auto it = items.find(id);
    return it == items.end() ? nullptr : &it->second;
}

void Registry::put(const Asset& asset) {
    items[asset.id] = asset;
}

bool Registry::remove(const std::string& id) {
    return items.erase(id) > 0;
}

std::vector<Asset> Registry::all_assets() const {
    std::vector<Asset> result;
    for (const auto& entry : items) result.push_back(entry.second);
    return result;
}

std::map<std::string, i64> Registry::status_counts() const {
    std::map<std::string, i64> counts;
    for (const char* status : {"DRAFT", "REVIEW", "APPROVED", "ARCHIVED"}) counts[status] = 0;
    for (const auto& entry : items) counts[entry.second.status] += 1;
    return counts;
}

}  // namespace engine
