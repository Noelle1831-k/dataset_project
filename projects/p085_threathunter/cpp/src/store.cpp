#include "app.hpp"

namespace th {

Event::Event() : eid(0), score(0), ts(0) {
}

Event::Event(int id, const std::string &h, const std::string &c, int s, int t)
    : eid(id), host(h), cat(c), score(s), ts(t) {
}

Store new_store() {
    Store store;
    store.revision = 0;
    return store;
}

Event *find_event(Store &store, int eid) {
    for (std::size_t i = 0; i < store.events.size(); i += 1) {
        if (store.events[i].eid == eid) {
            return &store.events[i];
        }
    }
    return nullptr;
}

bool has_event(Store &store, int eid) {
    return find_event(store, eid) != nullptr;
}

void insert_event(Store &store, const Event &event) {
    store.events.push_back(event);
    store.revision += 1;
}

void remove_event(Store &store, int eid) {
    std::size_t index = 0;
    while (index < store.events.size()) {
        if (store.events[index].eid == eid) {
            store.events.erase(store.events.begin() + (long)index);
            return;
        }
        index += 1;
    }
}

int event_count(Store &store) {
    return (int)store.events.size();
}

std::vector<int> sorted_ids(Store &store) {
    std::vector<int> ids;
    for (std::size_t i = 0; i < store.events.size(); i += 1) {
        ids.push_back(store.events[i].eid);
    }
    for (std::size_t i = 1; i < ids.size(); i += 1) {
        int key = ids[i];
        std::size_t j = i;
        while (j > 0 && ids[j - 1] > key) {
            ids[j] = ids[j - 1];
            j -= 1;
        }
        ids[j] = key;
    }
    return ids;
}

std::vector<Event> values(Store &store) {
    std::vector<Event> rows;
    std::vector<int> ids = sorted_ids(store);
    for (std::size_t i = 0; i < ids.size(); i += 1) {
        Event *event = find_event(store, ids[i]);
        if (event != nullptr) {
            rows.push_back(*event);
        }
    }
    return rows;
}

}  // namespace th
