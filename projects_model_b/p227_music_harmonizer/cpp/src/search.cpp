#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool comes_before(const Track *left, const Track *right, const string &mode) {
    if (mode == "score" && left->score != right->score) {
        return left->score > right->score;
    }
    if (mode == "level" && left->level != right->level) {
        return left->level > right->level;
    }
    if (mode == "key" && left->key != right->key) {
        return left->key < right->key;
    }
    return left->id < right->id;
}

} // namespace

FilterResult engine::filter_tracks(const Registry &registry,
                                   const FilterOptions &options) {
    FilterResult result;
    if (options.level_min > options.level_max) {
        result.status = Status::BadArg;
        return result;
    }
    result.rows = registry.all_tracks();
    vector<const Track *> kept;
    for (const Track *track : result.rows) {
        if (options.key.has_value() && track->key != options.key.value()) {
            continue;
        }
        if (options.style.has_value() && track->style != options.style.value()) {
            continue;
        }
        if (track->level < options.level_min || track->level > options.level_max) {
            continue;
        }
        kept.push_back(track);
    }
    sort(kept.begin(), kept.end(), [&options](const Track *left, const Track *right) {
        return comes_before(left, right, options.sort_mode);
    });
    if (options.top.has_value() && static_cast<i64>(kept.size()) > options.top.value()) {
        kept.resize(static_cast<size_t>(options.top.value()));
    }
    result.rows = kept;
    return result;
}
