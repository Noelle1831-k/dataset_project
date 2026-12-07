#include "common.hpp"

namespace engine::dom {
using namespace std;

static const map<string, int> MAJOR_SIGNATURE = {
    {"C", 0}, {"G", 1}, {"D", 2}, {"A", 3}, {"E", 4}, {"B", 5},
    {"F#", 6}, {"C#", 7}, {"F", -1}, {"Bb", -2}, {"Eb", -3},
    {"Ab", -4}, {"Db", -5}, {"Gb", -6}, {"Cb", -7}
};

static const map<string, int> MINOR_SIGNATURE = {
    {"A", 0}, {"E", 1}, {"B", 2}, {"F#", 3}, {"C#", 4}, {"G#", 5},
    {"D#", 6}, {"A#", 7}, {"D", -1}, {"G", -2}, {"C", -3}, {"F", -4},
    {"Bb", -5}, {"Eb", -6}, {"Ab", -7}
};

Track buildTrack(const string& id, const vector<int>& notes) {
    if (id.empty() || static_cast<int>(id.size()) > MAX_ID) throw CliError{Status::BadArg, ""};
    if (notes.empty() || static_cast<int>(notes.size()) > MAX_NOTES)
        throw CliError{Status::BadArg, ""};
    for (int pc : notes) {
        if (pc < 0 || pc > 11) throw CliError{Status::BadArg, ""};
    }
    Track track;
    track.id = id;
    track.notes = notes;
    return track;
}

int signatureIndex(int tonic, const string& mode) {
    string name = PITCH_NAMES[static_cast<size_t>((tonic + 12) % 12)];
    const map<string, int>& table = mode == "major" ? MAJOR_SIGNATURE : MINOR_SIGNATURE;
    auto found = table.find(name);
    return found == table.end() ? 0 : found->second;
}

string formatSignature(int index) {
    if (index > 0) return to_string(index) + "s";
    if (index < 0) return to_string(-index) + "f";
    return "0";
}

const array<int, 7>& scaleFor(const string& mode) {
    return mode == "major" ? MAJOR_INTERVALS : MINOR_INTERVALS;
}
}
