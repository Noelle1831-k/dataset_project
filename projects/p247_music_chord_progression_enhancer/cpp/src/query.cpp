// Harmonic lookups: base weights, function classes, tension and SHOW rows.

#include "app.hpp"

static const int BASE_MAJOR[7] = {0, 20, 15, 10, 25, 5, 35};
static const int BASE_MINOR[7] = {0, 30, 15, 12, 25, 8, 35};
static const bool DIATONIC_MAJOR[7] = {false, true, true, false, false, true, true};
static const bool DIATONIC_MINOR[7] = {true, true, false, true, true, false, false};

const int *baseTable(const std::string &mode) {
    if (mode == "major") {
        return BASE_MAJOR;
    }
    return BASE_MINOR;
}

bool diatonicMinor(const std::string &mode, int deg) {
    if (deg < 0 || deg > 6) {
        return false;
    }
    if (mode == "major") {
        return DIATONIC_MAJOR[deg];
    }
    return DIATONIC_MINOR[deg];
}

std::string funcClass(int deg) {
    if (deg == 0 || deg == 2 || deg == 5) {
        return "TONIC";
    }
    if (deg == 1 || deg == 3) {
        return "SUBDOMINANT";
    }
    return "DOMINANT";
}

int chordTension(const Chord &ch, const std::string &mode) {
    const int *base = baseTable(mode);
    int total = base[ch.deg] + extWeight(ch.ext) + ch.bass * 12;
    if (ch.minor != diatonicMinor(mode, ch.deg)) {
        total += 8;
    }
    return total;
}

int progressionTension(const Prog &prog) {
    int total = 0;
    const int *table = baseTable(prog.mode);
    for (size_t i = 0; i < prog.chords.size(); ++i) {
        const Chord &ch = prog.chords[i];
        total += table[ch.deg] + extWeight(ch.ext) + ch.bass * 12;
        if (ch.minor != diatonicMinor(prog.mode, ch.deg)) {
            total += 8;
        }
    }
    return total;
}

std::vector<std::string> opShow(Store &store, const std::vector<std::string> &args) {
    if (args.size() < 1 || args.size() > 2) {
        return std::vector<std::string>(1, "ERR SYNTAX");
    }
    const std::string &pid = args[0];
    if (!validId(pid)) {
        return std::vector<std::string>(1, "ERR ID");
    }
    Prog *prog = store.get(pid);
    if (prog == NULL) {
        return std::vector<std::string>(1, "ERR NO_PROGRESSION");
    }
    std::string want = "";
    bool filtered = false;
    if (args.size() == 2) {
        want = args[1];
        if (want != "TONIC" && want != "SUBDOMINANT" && want != "DOMINANT") {
            return std::vector<std::string>(1, "ERR ARG");
        }
        filtered = true;
    }
    std::vector<std::string> lines;
    lines.push_back("SHOW " + pid + " " + std::to_string(prog->chords.size()));
    int pos = 0;
    for (size_t i = 0; i < prog->chords.size(); ++i) {
        pos += 1;
        std::string tag = funcClass(prog->chords[i].deg);
        if (filtered && tag != want) {
            continue;
        }
        std::string body = renderChord(prog->chords[i]) + " " + tag + " ";
        body += std::to_string(chordTension(prog->chords[i], prog->mode));
        lines.push_back("CHORD " + std::to_string(pos) + " " + body);
    }
    return lines;
}
