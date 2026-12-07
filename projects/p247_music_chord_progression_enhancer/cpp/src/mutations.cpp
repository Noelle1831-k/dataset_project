// State transitions for LOAD / ADD / SET / DEL with invariant ordering.

#include "app.hpp"

static std::vector<std::string> fail(const std::string &code) {
    return std::vector<std::string>(1, code);
}

std::vector<std::string> opLoad(Store &store, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return fail("ERR SYNTAX");
    }
    std::string pid = args[0];
    if (!validId(pid)) {
        return fail("ERR ID");
    }
    std::string key;
    if (!parseKey(args[1], key)) {
        return fail("ERR KEY");
    }
    std::string mode;
    if (!parseMode(args[2], mode)) {
        return fail("ERR MODE");
    }
    std::vector<Chord> chords;
    if (!splitChords(args[3], chords)) {
        return fail("ERR CHORD");
    }
    if ((int)chords.size() > MAX_CHORDS) {
        return fail("ERR LIMIT");
    }
    if (store.exists(pid)) {
        return fail("ERR DUP_ID");
    }
    if (store.count() >= MAX_PROGS) {
        return fail("ERR LIMIT");
    }
    hist.recordLoad(pid);
    store.create(pid, key, mode, chords);
    std::string line = "OK LOAD " + pid + " " + std::to_string(chords.size());
    return std::vector<std::string>(1, line);
}

std::vector<std::string> opAdd(Store &store, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return fail("ERR SYNTAX");
    }
    std::string pid = args[0];
    if (!validId(pid)) {
        return fail("ERR ID");
    }
    Prog *prog = store.get(pid);
    if (prog == NULL) {
        return fail("ERR NO_PROGRESSION");
    }
    int pos = 0;
    if (!parseInteger(args[1], pos)) {
        return fail("ERR ARG");
    }
    Chord ch;
    if (!parseChord(args[2], ch)) {
        return fail("ERR CHORD");
    }
    int n = (int)prog->chords.size();
    if (pos < 1 || pos > n + 1) {
        return fail("ERR RANGE");
    }
    if (n >= MAX_CHORDS) {
        return fail("ERR LIMIT");
    }
    hist.recordEdit(pid, prog->chords);
    prog->chords.insert(prog->chords.begin() + (pos - 1), ch);
    std::string line = "OK ADD " + pid + " " + std::to_string(pos) + " " + std::to_string(n + 1);
    return std::vector<std::string>(1, line);
}

std::vector<std::string> opSet(Store &store, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return fail("ERR SYNTAX");
    }
    std::string pid = args[0];
    if (!validId(pid)) {
        return fail("ERR ID");
    }
    Prog *prog = store.get(pid);
    if (prog == NULL) {
        return fail("ERR NO_PROGRESSION");
    }
    int pos = 0;
    if (!parseInteger(args[1], pos)) {
        return fail("ERR ARG");
    }
    Chord ch;
    if (!parseChord(args[2], ch)) {
        return fail("ERR CHORD");
    }
    int n = (int)prog->chords.size();
    if (pos < 1 || pos > n) {
        return fail("ERR RANGE");
    }
    hist.recordEdit(pid, prog->chords);
    prog->chords[pos - 1] = ch;
    std::string line = "OK SET " + pid + " " + std::to_string(pos) + " " + renderChord(ch);
    return std::vector<std::string>(1, line);
}

std::vector<std::string> opDel(Store &store, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return fail("ERR SYNTAX");
    }
    std::string pid = args[0];
    if (!validId(pid)) {
        return fail("ERR ID");
    }
    Prog *prog = store.get(pid);
    if (prog == NULL) {
        return fail("ERR NO_PROGRESSION");
    }
    int pos = 0;
    if (!parseInteger(args[1], pos)) {
        return fail("ERR ARG");
    }
    int n = (int)prog->chords.size();
    if (pos < 1 || pos > n) {
        return fail("ERR RANGE");
    }
    hist.recordEdit(pid, prog->chords);
    prog->chords.erase(prog->chords.begin() + (pos - 1));
    std::string line = "OK DEL " + pid + " " + std::to_string(n - 1);
    return std::vector<std::string>(1, line);
}
