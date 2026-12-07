#include "common.hpp"
using namespace std;
using namespace engine;

static bool includes(const vector<string> &items, const string &value) {
    return find(items.begin(), items.end(), value) != items.end();
}

static int compareClips(const Clip *left, const Clip *right,
                        const string &key, bool descending) {
    int outcome = 0;
    if (key == "start") {
        outcome = left->start < right->start ? -1 : (left->start > right->start ? 1 : 0);
    } else if (key == "dur") {
        outcome = left->duration() < right->duration() ? -1 :
                  (left->duration() > right->duration() ? 1 : 0);
    } else if (key == "id") {
        outcome = left->ident < right->ident ? -1 : (left->ident > right->ident ? 1 : 0);
    } else if (key == "effect") {
        outcome = left->effect < right->effect ? -1 : (left->effect > right->effect ? 1 : 0);
    } else {
        outcome = left->asset < right->asset ? -1 : (left->asset > right->asset ? 1 : 0);
    }
    if (outcome != 0) {
        return descending ? -outcome : outcome;
    }
    if (left->start != right->start) {
        return left->start < right->start ? -1 : 1;
    }
    if (left->ident == right->ident) {
        return 0;
    }
    return left->ident < right->ident ? -1 : 1;
}

vector<const Clip *> engine::selectClips(const Registry &registry, const Values &values) {
    if (values.count("kind") != 0 && !includes(KINDS, values.at("kind"))) {
        throw ProtocolError("SYNTAX");
    }
    if (values.count("effect") != 0 && !includes(EFFECTS, values.at("effect"))) {
        throw ProtocolError("SYNTAX");
    }
    if (values.count("track") != 0 && !includes(TRACKS, values.at("track"))) {
        throw ProtocolError("SYNTAX");
    }
    string sortKey = values.count("sort") ? values.at("sort") : "start";
    if (!includes({"start", "dur", "id", "effect", "asset"}, sortKey)) {
        throw ProtocolError("SYNTAX");
    }
    string order = values.count("order") ? values.at("order") : "asc";
    if (order != "asc" && order != "desc") {
        throw ProtocolError("SYNTAX");
    }
    optional<i64> low;
    optional<i64> high;
    if (values.count("min") != 0) {
        low = intField(values, "min", nullopt, 0, MAX_TIME);
    }
    if (values.count("max") != 0) {
        high = intField(values, "max", nullopt, 0, MAX_TIME);
    }
    if (low.has_value() && high.has_value() && *low > *high) {
        throw ProtocolError("RANGE");
    }
    i64 limit = intField(values, "limit", MAX_CLIPS, 0, MAX_CLIPS);
    vector<const Clip *> selected;
    for (const string &ident : registry.order) {
        auto found = registry.clips.find(ident);
        if (found == registry.clips.end()) {
            continue;
        }
        const Clip &clip = found->second;
        const Asset &asset = registry.assets.at(clip.asset);
        if (values.count("kind") != 0 && asset.kind != values.at("kind")) {
            continue;
        }
        if (values.count("effect") != 0 && clip.effect != values.at("effect")) {
            continue;
        }
        if (values.count("track") != 0 && clip.track != values.at("track")) {
            continue;
        }
        if (low.has_value() && clip.duration() < *low) {
            continue;
        }
        if (high.has_value() && clip.duration() > *high) {
            continue;
        }
        selected.push_back(&clip);
    }
    bool descending = order == "desc";
    sort(selected.begin(), selected.end(), [&](const Clip *a, const Clip *b) {
        return compareClips(a, b, sortKey, descending) < 0;
    });
    if (static_cast<i64>(selected.size()) > limit) {
        selected.resize(static_cast<size_t>(limit));
    }
    return selected;
}

string engine::renderClip(const Registry &registry, const Clip &clip) {
    const Asset &asset = registry.getAsset(clip.asset);
    return "CLIP id=" + clip.ident + " asset=" + clip.asset + " kind=" + asset.kind +
           " track=" + clip.track + " start=" + to_string(clip.start) +
           " dur=" + to_string(clip.duration()) + " effect=" + clip.effect +
           " strength=" + to_string(clip.strength) + " gain=" + to_string(clip.gain);
}

vector<string> engine::runFilter(const Registry &registry,
                                 const vector<string> &tokens) {
    Values values = parseKv(tokens,
        {"kind", "effect", "min", "max", "track", "sort", "order", "limit"}, {});
    vector<const Clip *> selected = selectClips(registry, values);
    vector<string> lines = {"OK FILTER count=" + to_string(selected.size())};
    for (const Clip *clip : selected) {
        lines.push_back(renderClip(registry, *clip));
    }
    return lines;
}
