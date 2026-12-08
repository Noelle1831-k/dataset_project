#include "common.hpp"

using namespace std;
using namespace engine;

static bool srch_matches(const Chord &chord, const Filter &filter) {
    if (filter.hasRoot && chord.root != filter.root) {
        return false;
    }
    if (filter.hasQuality && chord.quality != filter.quality) {
        return false;
    }
    if (filter.hasMinBeats && chord.beats < filter.minBeats) {
        return false;
    }
    if (filter.hasMaxBeats && chord.beats > filter.maxBeats) {
        return false;
    }
    return true;
}

vector<const Chord *> engine::srch_select(const Registry &registry, const Filter &filter) {
    vector<const Chord *> chosen;
    for (const string &cid : registry.order) {
        const Chord &chord = registry.items.at(cid);
        if (srch_matches(chord, filter)) {
            chosen.push_back(&chord);
        }
    }
    return chosen;
}

vector<string> engine::srch_render(const Registry &registry, const Filter &filter) {
    vector<const Chord *> chosen = srch_select(registry, filter);
    sort(chosen.begin(), chosen.end(), [&registry, &filter](const Chord *left, const Chord *right) {
        if (filter.sort == "score") {
            i64 leftScore = dom_score(left->root, left->quality, left->beats,
                                      registry.previous_root(left->cid));
            i64 rightScore = dom_score(right->root, right->quality, right->beats,
                                       registry.previous_root(right->cid));
            if (leftScore != rightScore) {
                return leftScore > rightScore;
            }
        }
        return left->cid < right->cid;
    });
    size_t take = chosen.size();
    if (filter.hasLimit) {
        take = min(take, static_cast<size_t>(filter.limit));
    }
    vector<string> lines;
    lines.push_back("MATCH " + to_string(take));
    for (size_t index = 0; index < take; ++index) {
        const Chord *chord = chosen[index];
        lines.push_back(dom_row(*chord, registry.previous_root(chord->cid)));
    }
    return lines;
}
