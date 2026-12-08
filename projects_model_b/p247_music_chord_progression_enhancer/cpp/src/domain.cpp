#include "common.hpp"

using namespace std;
using namespace engine;

int engine::dom_root_index(const string &root) {
    auto found = find(ROOTS.begin(), ROOTS.end(), root);
    return found == ROOTS.end() ? -1 : static_cast<int>(distance(ROOTS.begin(), found));
}

i64 engine::dom_interval_bonus(const string &previousRoot, const string &root) {
    if (previousRoot.empty()) {
        return 0;
    }
    static const i64 bonus[7] = {30, 10, 50, 20, 40, 25, 15};
    int distanceValue = abs(dom_root_index(previousRoot) - dom_root_index(root));
    int folded = min(distanceValue, 7 - distanceValue);
    return bonus[folded];
}

i64 engine::dom_score(const string &root, const string &quality, int beats,
                      const string &previousRoot) {
    return TENSION.at(quality) + dom_interval_bonus(previousRoot, root) + static_cast<i64>(beats) * 5;
}

Chord engine::dom_make_chord(const string &cid, const string &root, const string &quality,
                             int beats, int seq) {
    if (find(ROOTS.begin(), ROOTS.end(), root) == ROOTS.end() ||
        find(QUALITIES.begin(), QUALITIES.end(), quality) == QUALITIES.end() ||
        beats < 1 || beats > 16 || seq < 0) {
        throw CommandError("ERR BAD_VALUE");
    }
    Chord chord;
    chord.cid = cid;
    chord.root = root;
    chord.quality = quality;
    chord.beats = beats;
    chord.seq = seq;
    return chord;
}

string engine::dom_row(const Chord &chord, const string &previousRoot) {
    ostringstream out;
    out << "CHORD " << chord.cid << ' ' << chord.root << ' ' << chord.quality << ' '
        << chord.beats << ' ' << dom_score(chord.root, chord.quality, chord.beats, previousRoot);
    return out.str();
}
