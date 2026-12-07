#include "app.hpp"

namespace store {

Port newPort(const string &id, long long port, const string &proto,
             const string &action, long long score) {
    Port item;
    item.id = id;
    item.port = port;
    item.proto = proto;
    item.action = action;
    item.score = score;
    item.hits = 0;
    item.accepted = 0;
    item.denied = 0;
    item.bytes = 0;
    return item;
}

Registry newRegistry() {
    Registry reg;
    reg.capacity = limits::MAX_PORTS;
    reg.ports.reserve(static_cast<size_t>(limits::MAX_PORTS));
    return reg;
}

size_t countPorts(const Registry &reg) {
    return reg.ports.size();
}

bool isFull(const Registry &reg) {
    return static_cast<int>(reg.ports.size()) >= reg.capacity;
}

Port *findById(Registry &reg, const string &id) {
    for (size_t index = 0; index < reg.ports.size(); index += 1) {
        if (reg.ports[index].id == id) {
            return &reg.ports[index];
        }
    }
    return nullptr;
}

Port *findByBinding(Registry &reg, long long port, const string &proto) {
    for (size_t index = 0; index < reg.ports.size(); index += 1) {
        Port &item = reg.ports[index];
        if (item.port == port && item.proto == proto) {
            return &item;
        }
    }
    return nullptr;
}

int indexOf(const Registry &reg, const string &id) {
    for (size_t index = 0; index < reg.ports.size(); index += 1) {
        if (reg.ports[index].id == id) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

void insertPort(Registry &reg, const Port &item) {
    reg.ports.push_back(item);
}

bool removePort(Registry &reg, const string &id, Port &removed) {
    int index = indexOf(reg, id);
    if (index < 0) {
        return false;
    }
    removed = reg.ports[static_cast<size_t>(index)];
    reg.ports.erase(reg.ports.begin() + index);
    return true;
}

bool replacePort(Registry &reg, const string &id, const Port &snapshot) {
    int index = indexOf(reg, id);
    if (index < 0) {
        return false;
    }
    Port restored = snapshot;
    restored.id = id;
    reg.ports[static_cast<size_t>(index)] = restored;
    return true;
}

const vector<Port> &allPorts(const Registry &reg) {
    return reg.ports;
}

}  // namespace store
