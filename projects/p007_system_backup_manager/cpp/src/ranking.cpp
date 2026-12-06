#include "app.hpp"

int volume_sort_key(const Volume &vol) {
    int id = -1;
    if (!numeric_id(vol.vid, 'V', id)) {
        return -1;
    }
    return id;
}

std::vector<Volume *> sorted_volumes(Vault &vault) {
    std::vector<Volume *> vols;
    for (std::size_t i = 0; i < vault.volumes.size(); ++i) {
        vols.push_back(&vault.volumes[i]);
    }
    for (std::size_t i = 1; i < vols.size(); ++i) {
        Volume *key = vols[i];
        std::size_t j = i;
        while (j > 0 && volume_sort_key(*vols[j - 1]) > volume_sort_key(*key)) {
            vols[j] = vols[j - 1];
            j -= 1;
        }
        vols[j] = key;
    }
    return vols;
}

Volume *rank_best(std::vector<Volume *> &vols) {
    Volume *best = NULL;
    long long best_value = 0;
    for (std::size_t i = 0; i < vols.size(); ++i) {
        long long value = vols[i]->savings();
        if (best == NULL) {
            best = vols[i];
            best_value = value;
            continue;
        }
        if (value > best_value) {
            best = vols[i];
            best_value = value;
        } else if (value == best_value &&
                   volume_sort_key(*vols[i]) < volume_sort_key(*best)) {
            best = vols[i];
        }
    }
    return best;
}

std::vector<Snapshot> select_recent(const Volume &vol, int limit) {
    std::vector<Snapshot> chosen;
    int cap = limit;
    if (cap > MAX_LIMIT) {
        cap = MAX_LIMIT;
    }
    if (cap < MIN_LIMIT) {
        return chosen;
    }
    int index = static_cast<int>(vol.snaps.size()) - 1;
    while (index >= 0 && static_cast<int>(chosen.size()) < cap) {
        chosen.push_back(vol.snaps[static_cast<std::size_t>(index)]);
        index -= 1;
    }
    return chosen;
}
