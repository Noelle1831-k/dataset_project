#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::matches(const Clip &clip, i64 minMotion, const string &tag) {
    if (clip.motion < minMotion) {
        return false;
    }
    if (tag != TAG_ANY && clip.tag != tag) {
        return false;
    }
    return true;
}

bool engine::clipLess(const Clip &left, const Clip &right) {
    if (left.motion != right.motion) {
        return left.motion > right.motion;
    }
    if (left.durationMs != right.durationMs) {
        return left.durationMs > right.durationMs;
    }
    return left.id < right.id;
}

vector<Clip> engine::filterClips(const map<string, Clip> &clips, i64 minMotion,
                                 const string &tag) {
    vector<Clip> found;
    for (auto it = clips.begin(); it != clips.end(); ++it) {
        if (matches(it->second, minMotion, tag)) {
            found.push_back(it->second);
        }
    }
    sort(found.begin(), found.end(), clipLess);
    return found;
}

vector<Effect> engine::cellEffects(const Registry &registry, i64 speedBp) {
    vector<Effect> effects;
    for (auto it = registry.cells.begin(); it != registry.cells.end(); ++it) {
        const Clip *clip = registry.findClip(it->second);
        if (clip == nullptr) {
            continue;
        }
        Effect row;
        row.cell = it->first;
        row.clip = *clip;
        row.eff = effectiveMs(clip->durationMs, speedBp);
        effects.push_back(row);
    }
    return effects;
}

static bool effectLess(const Effect &left, const Effect &right) {
    if (left.clip.motion != right.clip.motion) {
        return left.clip.motion > right.clip.motion;
    }
    if (left.eff != right.eff) {
        return left.eff > right.eff;
    }
    return left.clip.id < right.clip.id;
}

vector<Effect> engine::topRows(const vector<Effect> &effects, i64 limit) {
    if (limit <= 0) {
        return {};
    }
    vector<Effect> ordered = effects;
    sort(ordered.begin(), ordered.end(), effectLess);
    i64 count = static_cast<i64>(ordered.size());
    if (limit < count) {
        count = limit;
    }
    ordered.resize(static_cast<size_t>(count));
    return ordered;
}
