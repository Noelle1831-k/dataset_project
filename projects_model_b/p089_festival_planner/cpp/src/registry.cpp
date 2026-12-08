#include "common.hpp"

using namespace std;
using namespace engine;

void engine::reg_reset(Registry &reg, i64 budget, i64 capacity, i64 weather, i64 competition) {
    reg = Registry{};
    reg.initialized = true;
    reg.budget = budget;
    reg.capacity = capacity;
    reg.weather = weather;
    reg.competition = competition;
}

size_t engine::reg_find_index(const Registry &reg, const string &id) {
    for (size_t i = 0; i < reg.artists.size(); ++i) {
        if (reg.artists[i].id == id) {
            return i;
        }
    }
    return reg.artists.size();
}

const Artist *engine::reg_find(const Registry &reg, const string &id) {
    size_t index = reg_find_index(reg, id);
    return index == reg.artists.size() ? nullptr : &reg.artists[index];
}

Artist *engine::reg_find_mut(Registry &reg, const string &id) {
    for (auto &artist : reg.artists) {
        if (artist.id == id) {
            return &artist;
        }
    }
    return nullptr;
}

void engine::reg_add(Registry &reg, const Artist &artist) {
    if (reg.artists.size() >= MAX_ARTISTS) {
        throw Status::Limit;
    }
    reg.artists.push_back(artist);
}

bool engine::reg_remove(Registry &reg, const string &id) {
    size_t index = reg_find_index(reg, id);
    if (index == reg.artists.size()) {
        return false;
    }
    reg.artists.erase(reg.artists.begin() + static_cast<long>(index));
    return true;
}

vector<size_t> engine::reg_active_indices(const Registry &reg) {
    vector<size_t> indices;
    for (size_t i = 0; i < reg.artists.size(); ++i) {
        if (reg.artists[i].active) {
            indices.push_back(i);
        }
    }
    return indices;
}

i64 engine::reg_sum_active(const Registry &reg, bool use_fee) {
    i64 total = 0;
    for (const auto &artist : reg.artists) {
        if (artist.active) {
            total += use_fee ? artist.fee : artist.draw;
        }
    }
    return total;
}

int engine::reg_genre_count(const Registry &reg) {
    set<string> genres;
    for (const auto &artist : reg.artists) {
        if (artist.active) {
            genres.insert(artist.genre);
        }
    }
    return static_cast<int>(genres.size());
}
