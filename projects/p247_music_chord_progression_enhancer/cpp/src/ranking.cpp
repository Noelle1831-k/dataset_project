// Deterministic ordering: RANK table plus EXT/SUB/INV candidate lists.

#include "app.hpp"

struct Cand {
    int cost;
    int order;
    Chord chord;
};

static bool candLess(const Cand &a, const Cand &b) {
    if (a.cost != b.cost) {
        return a.cost < b.cost;
    }
    return a.order < b.order;
}

struct RankRow {
    std::string id;
    int score;
};

static bool rankGreater(const RankRow &a, const RankRow &b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }
    return a.id < b.id;
}

std::vector<std::string> opRank(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return std::vector<std::string>(1, "ERR SYNTAX");
    }
    int k = 0;
    if (!parseInteger(args[0], k)) {
        return std::vector<std::string>(1, "ERR ARG");
    }
    if (k < 1) {
        return std::vector<std::string>(1, "ERR RANGE");
    }
    std::vector<RankRow> rows;
    std::vector<std::string> ids = store.ids();
    for (size_t i = 0; i < ids.size(); ++i) {
        Prog *prog = store.get(ids[i]);
        RankRow row;
        row.id = ids[i];
        row.score = progressionScore(*prog);
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), rankGreater);
    int limit = k;
    if (limit > (int)rows.size()) {
        limit = (int)rows.size();
    }
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(limit));
    for (int i = 0; i < limit; ++i) {
        std::string line = "ROW " + std::to_string(i + 1) + " " + rows[i].id;
        line += " " + std::to_string(rows[i].score);
        lines.push_back(line);
    }
    return lines;
}

static std::vector<Cand> extCandidates(const Chord &ch) {
    std::vector<Cand> out;
    for (int e = 1; e <= 6; ++e) {
        if (e == ch.ext) {
            continue;
        }
        Cand cand;
        cand.cost = extWeight(e) - extWeight(ch.ext);
        cand.order = e;
        cand.chord = ch;
        cand.chord.ext = e;
        if (e == 5) {
            cand.chord.minor = true;
        }
        out.push_back(cand);
    }
    std::sort(out.begin(), out.end(), candLess);
    return out;
}

static std::vector<Cand> subCandidates(const Chord &ch, const std::string &mode) {
    const int *table = baseTable(mode);
    std::vector<Cand> out;
    int steps[3] = {2, 3, 4};
    for (int i = 0; i < 3; ++i) {
        int deg = (ch.deg + steps[i]) % 7;
        Cand cand;
        cand.order = deg;
        cand.cost = table[deg] - table[ch.deg];
        if (cand.cost < 0) {
            cand.cost = -cand.cost;
        }
        cand.chord = ch;
        cand.chord.deg = deg;
        cand.chord.ext = 0;
        cand.chord.minor = diatonicMinor(mode, deg);
        if (cand.chord.minor != ch.minor) {
            cand.cost += 6;
        }
        out.push_back(cand);
    }
    std::sort(out.begin(), out.end(), candLess);
    return out;
}

static std::vector<Cand> invCandidates(const Chord &ch) {
    std::vector<Cand> out;
    for (int b = 1; b <= 3; ++b) {
        if (b == ch.bass) {
            continue;
        }
        Cand cand;
        cand.order = b;
        cand.cost = (b > ch.bass ? b - ch.bass : ch.bass - b) * 12;
        cand.chord = ch;
        cand.chord.bass = b;
        out.push_back(cand);
    }
    std::sort(out.begin(), out.end(), candLess);
    return out;
}

std::vector<std::string> opSuggest(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 3) {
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
    int pos = 0;
    if (!parseInteger(args[1], pos)) {
        return std::vector<std::string>(1, "ERR ARG");
    }
    std::string kind = args[2];
    if (kind != "EXT" && kind != "SUB" && kind != "INV") {
        return std::vector<std::string>(1, "ERR ARG");
    }
    int n = (int)prog->chords.size();
    if (pos < 1 || pos > n) {
        return std::vector<std::string>(1, "ERR RANGE");
    }
    Chord ch = prog->chords[pos - 1];
    std::vector<Cand> cands;
    int keep = 3;
    if (kind == "EXT") {
        cands = extCandidates(ch);
        keep = 4;
    } else if (kind == "SUB") {
        cands = subCandidates(ch, prog->mode);
    } else {
        cands = invCandidates(ch);
    }
    if (keep > (int)cands.size()) {
        keep = (int)cands.size();
    }
    std::vector<std::string> lines;
    std::string head = "SUGGEST " + pid + " " + std::to_string(pos) + " " + kind;
    head += " " + std::to_string(keep);
    lines.push_back(head);
    for (int i = 0; i < keep; ++i) {
        std::string line = "CAND " + std::to_string(i + 1) + " " + renderChord(cands[i].chord);
        line += " " + std::to_string(cands[i].cost);
        lines.push_back(line);
    }
    return lines;
}
