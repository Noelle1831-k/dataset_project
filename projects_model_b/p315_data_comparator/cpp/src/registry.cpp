#include "common.hpp"

using namespace std;
namespace engine {

bool reg_contains(const Registry& registry, const string& ident) {
    return registry.items.find(ident) != registry.items.end();
}

Dataset* reg_get(Registry& registry, const string& ident) {
    auto found = registry.items.find(ident);
    if (found == registry.items.end()) {
        return nullptr;
    }
    return &found->second;
}

Dataset& reg_add(Registry& registry, const string& ident, int ncols) {
    registry.items[ident] = dom_make_dataset(ident, ncols);
    registry.created += 1;
    return registry.items[ident];
}

size_t reg_total_rows(const Registry& registry) {
    size_t total = 0;
    for (const auto& entry : registry.items) {
        total += entry.second.rows.size();
    }
    return total;
}

}
