#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

void jrn_record(Journal &journal, const Photo &photo) {
    journal.history[photo.photo_id].push_back(photo);
}

bool jrn_rewind(Journal &journal, const string &photo_id, i64 steps,
                Photo &snapshot) {
    auto found = journal.history.find(photo_id);
    if (found == journal.history.end()) {
        return false;
    }
    vector<Photo> &history = found->second;
    if (steps < 1 || static_cast<size_t>(steps) >= history.size()) {
        return false;
    }
    const size_t target = history.size() - 1 - static_cast<size_t>(steps);
    snapshot = history[target];
    history.resize(target + 1);
    return true;
}

size_t jrn_depth(const Journal &journal, const string &photo_id) {
    auto found = journal.history.find(photo_id);
    return found == journal.history.end() ? 0 : found->second.size();
}

}  // namespace engine
