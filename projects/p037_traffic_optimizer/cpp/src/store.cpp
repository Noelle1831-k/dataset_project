#include "app.hpp"

int Store::find(int road_id) const {
    std::unordered_map<int, int>::const_iterator it = by_id.find(road_id);
    if (it == by_id.end()) {
        return -1;
    }
    int index = it->second;
    if (index < 0 || index >= static_cast<int>(roads.size()) || !roads[index].active) {
        return -1;
    }
    return index;
}

int Store::find_any(int road_id) const {
    for (int i = static_cast<int>(roads.size()) - 1; i >= 0; i -= 1) {
        if (roads[i].road_id == road_id) {
            return i;
        }
    }
    return -1;
}

int Store::add(const Road &road) {
    int index = static_cast<int>(roads.size());
    roads.push_back(road);
    by_id[road.road_id] = index;
    return index;
}

void Store::deactivate(int index) {
    if (index < 0 || index >= static_cast<int>(roads.size())) {
        return;
    }
    roads[index].active = false;
    std::unordered_map<int, int>::iterator it = by_id.find(roads[index].road_id);
    if (it != by_id.end() && it->second == index) {
        by_id.erase(it);
    }
}

void Store::activate(int index) {
    if (index < 0 || index >= static_cast<int>(roads.size())) {
        return;
    }
    roads[index].active = true;
    by_id[roads[index].road_id] = index;
}

std::vector<int> Store::outgoing(int node) const {
    std::vector<int> result;
    for (int i = 0; i < static_cast<int>(roads.size()); i += 1) {
        if (roads[i].active && roads[i].src == node) {
            result.push_back(i);
        }
    }
    return result;
}

int Store::active_count() const {
    int count = 0;
    for (const Road &road : roads) {
        if (road.active) {
            count += 1;
        }
    }
    return count;
}
