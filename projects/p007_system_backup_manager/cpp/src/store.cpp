#include "app.hpp"

Snapshot::Snapshot()
    : sid(0), kind("full"), items(0), logical(0), stored(0), parent(-1), origin("") {
}

Snapshot::Snapshot(int sid, const std::string &kind, long long items, long long logical,
                   long long stored, int parent, const std::string &origin)
    : sid(sid), kind(kind), items(items), logical(logical), stored(stored),
      parent(parent), origin(origin) {
}

long long Snapshot::savings() const {
    return logical - stored;
}

std::string Snapshot::label() const {
    if (kind == "full") {
        return "F";
    }
    return "I" + std::to_string(parent);
}

Volume::Volume() : size(0), comp(0) {
}

Volume::Volume(const std::string &vid, const std::string &name, long long size, int comp)
    : vid(vid), name(name), size(size), comp(comp) {
}

int Volume::ratio() const {
    if (comp == 1) {
        return 35;
    }
    return 0;
}

bool Volume::has_full() const {
    for (std::size_t i = 0; i < snaps.size(); ++i) {
        if (snaps[i].kind == "full") {
            return true;
        }
    }
    return false;
}

std::pair<long long, long long> Volume::totals() const {
    long long logical = 0;
    long long stored = 0;
    for (std::size_t i = 0; i < snaps.size(); ++i) {
        logical += snaps[i].logical;
        stored += snaps[i].stored;
    }
    return std::make_pair(logical, stored);
}

long long Volume::savings() const {
    std::pair<long long, long long> sums = totals();
    return sums.first - sums.second;
}

void Volume::truncate(int sid) {
    while (static_cast<int>(snaps.size()) >= sid && !snaps.empty()) {
        snaps.pop_back();
    }
}

Vault::Vault() : next_vid(1) {
}

std::string Vault::alloc_vid() {
    std::string vid = "V" + std::to_string(next_vid);
    next_vid += 1;
    return vid;
}

Volume *Vault::find(const std::string &vid) {
    for (std::size_t i = 0; i < volumes.size(); ++i) {
        if (volumes[i].vid == vid) {
            return &volumes[i];
        }
    }
    return NULL;
}

const Volume *Vault::find(const std::string &vid) const {
    for (std::size_t i = 0; i < volumes.size(); ++i) {
        if (volumes[i].vid == vid) {
            return &volumes[i];
        }
    }
    return NULL;
}

Volume *Vault::find_name(const std::string &name) {
    for (std::size_t i = 0; i < volumes.size(); ++i) {
        if (volumes[i].name == name) {
            return &volumes[i];
        }
    }
    return NULL;
}

bool Vault::remove(const std::string &vid) {
    for (std::size_t i = 0; i < volumes.size(); ++i) {
        if (volumes[i].vid == vid) {
            volumes.erase(volumes.begin() + static_cast<std::ptrdiff_t>(i));
            return true;
        }
    }
    return false;
}

int Vault::count_snaps() const {
    int total = 0;
    for (std::size_t i = 0; i < volumes.size(); ++i) {
        total += static_cast<int>(volumes[i].snaps.size());
    }
    return total;
}
