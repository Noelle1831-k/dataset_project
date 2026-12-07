#include "app.hpp"
#include <algorithm>
#include <cctype>
#include <map>

namespace {

const char *ROMAN_MAJOR[12] = {
    "I", "bII", "II", "bIII", "III", "IV", "bV", "V", "bVI", "VI", "bVII", "VII"
};
const char *ROMAN_MINOR[12] = {
    "I", "bII", "II", "III", "#III", "IV", "#IV", "V", "VI", "#VI", "VII", "#VII"
};

bool containsOffset(const int *scale, int offset) {
    for (int i = 0; i < 7; i += 1) {
        if (scale[i] == offset) {
            return true;
        }
    }
    return false;
}

}

int chordTension(int pc, int qual, int key_root, const std::string &mode) {
    const int *scale = mode == "maj" ? MAJOR_SCALE : MINOR_SCALE;
    int offset = (pc - key_root) % 12;
    if (offset < 0) {
        offset += 12;
    }
    int base = QUALITY_TENSION[qual];
    if (!containsOffset(scale, offset)) {
        return base + 2;
    }
    return base;
}

std::string romanNumeral(int pc, int key_root, const std::string &mode, int qual) {
    int offset = (pc - key_root) % 12;
    if (offset < 0) {
        offset += 12;
    }
    std::string label = mode == "maj" ? ROMAN_MAJOR[offset] : ROMAN_MINOR[offset];
    if (qual == 1 || qual == 2 || qual == 5) {
        std::transform(label.begin(), label.end(), label.begin(), [](unsigned char ch) {
            return static_cast<char>(std::tolower(ch));
        });
    }
    return label;
}

std::vector<std::string> chordRows(const Track &track, int lo, int hi) {
    int end = hi < 0 ? track.length() - 1 : hi;
    std::vector<std::string> rows;
    int index = lo;
    while (index <= end) {
        if (index < 0 || index >= track.length()) {
            index += 1;
            continue;
        }
        const Chord &chord = track.chords[static_cast<std::size_t>(index)];
        int tension = chordTension(chord.pc, chord.qual, track.root, track.mode);
        rows.push_back(
            "CHORD " + std::to_string(index) + " " + canonicalChord(chord) + " " +
            romanNumeral(chord.pc, track.root, track.mode, chord.qual) + " " + std::to_string(tension)
        );
        index += 1;
    }
    return rows;
}

Pattern intervalPattern(const std::vector<Chord> &chords) {
    if (chords.size() < 3) {
        return {0, 0, 0};
    }
    std::vector<int> deltas;
    for (std::size_t i = 0; i + 1 < chords.size(); i += 1) {
        deltas.push_back((chords[i + 1].pc - chords[i].pc + 12) % 12);
    }
    std::map<std::pair<int, int>, int> counts;
    for (std::size_t i = 0; i + 1 < deltas.size(); i += 1) {
        std::pair<int, int> key(deltas[i], deltas[i + 1]);
        counts[key] += 1;
    }
    Pattern best = {0, 0, 0};
    for (std::map<std::pair<int, int>, int>::iterator it = counts.begin(); it != counts.end(); ++it) {
        if (it->second > best.count) {
            best.count = it->second;
            best.first = it->first.first;
            best.second = it->first.second;
        }
    }
    return best;
}
