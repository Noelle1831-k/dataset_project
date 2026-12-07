// Aggregate harmony metrics: cadence, unique degrees, score and STATS.

#include "app.hpp"

int cadenceBonus(const std::vector<Chord> &chords) {
    if (chords.size() < 2) {
        return 0;
    }
    int prev = chords[chords.size() - 2].deg;
    int last = chords[chords.size() - 1].deg;
    if (prev == 4 && last == 0) {
        return CADENCE_AUTHENTIC;
    }
    if (prev == 3 && last == 0) {
        return CADENCE_PLAGAL;
    }
    if (prev == 4 && last == 5) {
        return CADENCE_DECEPTIVE;
    }
    return 0;
}

int uniqueDegrees(const std::vector<Chord> &chords) {
    bool seen[7] = {false, false, false, false, false, false, false};
    for (size_t i = 0; i < chords.size(); ++i) {
        seen[chords[i].deg] = true;
    }
    int count = 0;
    for (int d = 0; d < 7; ++d) {
        if (seen[d]) {
            count += 1;
        }
    }
    return count;
}

void funcCounts(const std::vector<Chord> &chords, int *out) {
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    for (size_t i = 0; i < chords.size(); ++i) {
        std::string tag = funcClass(chords[i].deg);
        if (tag == "TONIC") {
            out[0] += 1;
        } else if (tag == "SUBDOMINANT") {
            out[1] += 1;
        } else {
            out[2] += 1;
        }
    }
}

int progressionScore(const Prog &prog) {
    int tension = progressionTension(prog);
    int bonus = cadenceBonus(prog.chords);
    int uniq = uniqueDegrees(prog.chords);
    int length = (int)prog.chords.size();
    int capped = length < 8 ? length : 8;
    return 500 + bonus + uniq * 12 + capped * 8 - tension / 2;
}

std::vector<std::string> opAnalyze(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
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
    int counts[3];
    funcCounts(prog->chords, counts);
    std::string head = "ANALYZE " + pid + " " + prog->key + " " + prog->mode;
    head += " " + std::to_string(prog->chords.size()) + " " + std::to_string(progressionTension(*prog));
    head += " " + std::to_string(cadenceBonus(prog->chords)) + " ";
    head += std::to_string(uniqueDegrees(prog->chords)) + " " + std::to_string(progressionScore(*prog));
    std::vector<std::string> lines;
    lines.push_back(head);
    lines.push_back("FUNC TONIC " + std::to_string(counts[0]));
    lines.push_back("FUNC SUBDOMINANT " + std::to_string(counts[1]));
    lines.push_back("FUNC DOMINANT " + std::to_string(counts[2]));
    return lines;
}

std::vector<std::string> opStats(Store &store, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return std::vector<std::string>(1, "ERR SYNTAX");
    }
    int progs = store.count();
    int chords = store.totalChords();
    int longest = store.longest();
    int avg = 0;
    if (progs != 0) {
        avg = chords / progs;
    }
    int authentic = 0;
    std::vector<std::string> ids = store.ids();
    for (size_t i = 0; i < ids.size(); ++i) {
        Prog *prog = store.get(ids[i]);
        if (cadenceBonus(prog->chords) == CADENCE_AUTHENTIC) {
            authentic += 1;
        }
    }
    std::string line = "STATS " + std::to_string(progs) + " " + std::to_string(chords);
    line += " " + std::to_string(avg) + " " + std::to_string(longest) + " " + std::to_string(authentic);
    return std::vector<std::string>(1, line);
}
