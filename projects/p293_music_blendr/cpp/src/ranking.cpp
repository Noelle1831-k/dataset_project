#include "app.hpp"

static const int RANK_MIN = 1;
static const int RANK_MAX = 200;

int score_of(const Track &track) {
    long long energy = static_cast<long long>(track.gain) * track.dur / 10000;
    int tempo = track.bpm * 2;
    int pitch = track.pitch;
    if (pitch < 0) {
        pitch = -pitch;
    }
    return static_cast<int>(energy) + tempo + pitch * 3;
}

bool parse_k(const std::vector<std::string> &args, int &k) {
    if (args.size() != 1) {
        return false;
    }
    if (!parse_int(args[0], k)) {
        return false;
    }
    if (k < RANK_MIN || k > RANK_MAX) {
        return false;
    }
    return true;
}

static int compare_entries(const RankEntry &left, const RankEntry &right) {
    if (left.score != right.score) {
        return left.score > right.score ? -1 : 1;
    }
    if (left.id < right.id) {
        return -1;
    }
    if (left.id > right.id) {
        return 1;
    }
    return 0;
}

std::vector<RankEntry> ordered(const Store &store) {
    std::vector<RankEntry> entries;
    std::vector<std::string> ids = store.ids();
    for (std::size_t i = 0; i < ids.size(); i += 1) {
        const Track *track = store.get(ids[i]);
        if (track == nullptr) {
            continue;
        }
        RankEntry entry;
        entry.id = track->id;
        entry.score = score_of(*track);
        entries.push_back(entry);
    }
    for (std::size_t i = 1; i < entries.size(); i += 1) {
        RankEntry key = entries[i];
        std::size_t j = i;
        while (j > 0 && compare_entries(entries[j - 1], key) > 0) {
            entries[j] = entries[j - 1];
            j -= 1;
        }
        entries[j] = key;
    }
    return entries;
}

std::vector<RankEntry> top_k(const Store &store, int k) {
    std::vector<RankEntry> entries = ordered(store);
    std::size_t limit = static_cast<std::size_t>(k);
    if (limit > entries.size()) {
        limit = entries.size();
    }
    std::vector<RankEntry> result;
    for (std::size_t i = 0; i < limit; i += 1) {
        result.push_back(entries[i]);
    }
    return result;
}

std::vector<std::string> render_rank(const std::vector<RankEntry> &entries) {
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(entries.size()));
    for (std::size_t i = 0; i < entries.size(); i += 1) {
        lines.push_back(entries[i].id + " " + std::to_string(entries[i].score));
    }
    return lines;
}
