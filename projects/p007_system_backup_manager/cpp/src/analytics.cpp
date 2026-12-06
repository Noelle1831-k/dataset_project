#include "app.hpp"

long long stored_bytes(long long logical, int ratio) {
    return (logical * static_cast<long long>(100 - ratio)) / 100;
}

long long savings_of(long long logical, long long stored) {
    if (logical <= stored) {
        return 0;
    }
    return logical - stored;
}

long long compression_gain(long long size, int ratio) {
    long long packed = stored_bytes(size, ratio);
    return size - packed;
}

long long restore_cost(const std::vector<Snapshot> &snaps, int sid) {
    if (sid < 1 || static_cast<std::size_t>(sid) > snaps.size()) {
        return -1;
    }
    std::size_t index = static_cast<std::size_t>(sid - 1);
    long long cost = snaps[index].logical;
    int cursor = sid - 2;
    while (cursor >= 0) {
        const Snapshot &prev = snaps[static_cast<std::size_t>(cursor)];
        if (prev.kind == "incr") {
            cost += prev.stored;
            cursor -= 1;
            continue;
        }
        break;
    }
    return cost;
}

long long checksum(long long cost, long long logical) {
    return (cost * 31 + logical) % MOD_CHECKSUM;
}

std::pair<long long, long long> vault_totals(const std::vector<Volume *> &vols) {
    long long logical = 0;
    long long stored = 0;
    for (std::size_t i = 0; i < vols.size(); ++i) {
        std::pair<long long, long long> sums = vols[i]->totals();
        logical += sums.first;
        stored += sums.second;
    }
    return std::make_pair(logical, stored);
}

std::string volume_line(const Volume &vol, const Volume *best) {
    std::pair<long long, long long> sums = vol.totals();
    std::string mark = "-";
    if (best != NULL && vol.vid == best->vid) {
        mark = "*";
    }
    return "  " + vol.vid + " name=" + vol.name + " comp=" + std::to_string(vol.comp) +
           " snaps=" + std::to_string(vol.snaps.size()) +
           " logical=" + std::to_string(sums.first) +
           " saving=" + std::to_string(sums.first - sums.second) + " " + mark;
}
