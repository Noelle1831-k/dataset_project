#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const vector<string> kEditFilters = {"bw", "sepia", "vintage", "artistic"};
}

Photo::Photo(string id, i64 pixel_count) : photo_id(std::move(id)), pixels(pixel_count) {}

i64 Photo::score() const {
    return pixels / 100 + intensity * 7 + revisions * 3;
}

SnapshotView Photo::snapshot() const {
    return SnapshotView{filter_name, intensity, revisions};
}

string engine::decode_filter(const string &name) {
    if (find(kEditFilters.begin(), kEditFilters.end(), name) == kEditFilters.end()) {
        throw EngineError("ARG");
    }
    return name;
}

bool engine::validate_apply(const Photo &photo, const string &filter_name, i64 intensity) {
    if (filter_name == "artistic" && photo.pixels < 10000) {
        throw EngineError("POLICY");
    }
    if (intensity < 0 || intensity > 100) {
        throw EngineError("RANGE");
    }
    return true;
}

bool engine::validate_update(const Photo &photo, i64 intensity) {
    if (photo.filter_name == "none") {
        throw EngineError("POLICY");
    }
    if (intensity < 0 || intensity > 100) {
        throw EngineError("RANGE");
    }
    return true;
}

bool engine::apply_edit(Photo &photo, const string &filter_name, i64 intensity) {
    photo.filter_name = filter_name;
    photo.intensity = intensity;
    photo.revisions += 1;
    return intensity >= kHighIntensity;
}

void engine::restore_photo(Photo &photo, const SnapshotView &snapshot) {
    photo.filter_name = snapshot.filter_name;
    photo.intensity = snapshot.intensity;
    photo.revisions = snapshot.revisions;
}
