#include "app.hpp"

static const int kPidMin = 1;
static const int kPidMax = 999999;

static bool mut_create(Store &store, const std::vector<std::string> &toks, std::string &line) {
    if (!arity(static_cast<int>(toks.size()), 3, 3)) {
        line = "ERR ARGS";
        return false;
    }
    int pid = 0;
    if (!parse_uint(toks[1], kPidMin, kPidMax, pid)) {
        line = "ERR ARGS";
        return false;
    }
    if (!valid_name(toks[2])) {
        line = "ERR ARGS";
        return false;
    }
    std::string cat;
    if (!parse_category(toks[3], cat)) {
        line = "ERR CAT";
        return false;
    }
    if (store.exists(pid)) {
        line = "ERR EXISTS";
        return false;
    }
    store.create(pid, toks[2], cat);
    line = "OK PALETTE " + std::to_string(pid);
    return true;
}

static bool mut_add(Store &store, const std::vector<std::string> &toks, std::string &line) {
    if (!arity(static_cast<int>(toks.size()), 3, 3)) {
        line = "ERR ARGS";
        return false;
    }
    int pid = 0;
    if (!parse_uint(toks[1], kPidMin, kPidMax, pid)) {
        line = "ERR ARGS";
        return false;
    }
    Palette *pal = store.get(pid);
    if (pal == nullptr) {
        line = "ERR NOENT";
        return false;
    }
    int r = 0;
    int g = 0;
    int b = 0;
    if (!parse_hex(toks[2], r, g, b)) {
        line = "ERR HEX";
        return false;
    }
    std::string note;
    if (!parse_note(toks[3], note)) {
        line = "ERR NOTE";
        return false;
    }
    Color color;
    if (!make_color(toks[2], note, color)) {
        line = "ERR HEX";
        return false;
    }
    pal->colors.push_back(color);
    int index = static_cast<int>(pal->colors.size()) - 1;
    line = "OK ADD " + std::to_string(pid) + " " + std::to_string(index);
    return true;
}

static bool mut_delete(Store &store, const std::vector<std::string> &toks, std::string &line) {
    if (!arity(static_cast<int>(toks.size()), 2, 2)) {
        line = "ERR ARGS";
        return false;
    }
    int pid = 0;
    int index = 0;
    if (!parse_uint(toks[1], kPidMin, kPidMax, pid)) {
        line = "ERR ARGS";
        return false;
    }
    if (!parse_uint(toks[2], 0, kPidMax, index)) {
        line = "ERR ARGS";
        return false;
    }
    Palette *pal = store.get(pid);
    if (pal == nullptr) {
        line = "ERR NOENT";
        return false;
    }
    if (index >= static_cast<int>(pal->colors.size())) {
        line = "ERR RANGE";
        return false;
    }
    pal->colors.erase(pal->colors.begin() + index);
    line = "OK DEL " + std::to_string(pid) + " " + std::to_string(index);
    return true;
}

static bool mut_move(Store &store, const std::vector<std::string> &toks, std::string &line) {
    if (!arity(static_cast<int>(toks.size()), 3, 3)) {
        line = "ERR ARGS";
        return false;
    }
    int pid = 0;
    int src = 0;
    int dst = 0;
    if (!parse_uint(toks[1], kPidMin, kPidMax, pid) ||
        !parse_uint(toks[2], 0, kPidMax, src) ||
        !parse_uint(toks[3], 0, kPidMax, dst)) {
        line = "ERR ARGS";
        return false;
    }
    Palette *pal = store.get(pid);
    if (pal == nullptr) {
        line = "ERR NOENT";
        return false;
    }
    int size = static_cast<int>(pal->colors.size());
    if (src >= size || dst >= size) {
        line = "ERR RANGE";
        return false;
    }
    Color picked = pal->colors[src];
    pal->colors.erase(pal->colors.begin() + src);
    pal->colors.insert(pal->colors.begin() + dst, picked);
    line = "OK MOVE " + std::to_string(pid) + " " + std::to_string(dst);
    return true;
}

static bool mut_dup(Store &store, const std::vector<std::string> &toks, std::string &line) {
    if (!arity(static_cast<int>(toks.size()), 2, 2)) {
        line = "ERR ARGS";
        return false;
    }
    int pid = 0;
    int index = 0;
    if (!parse_uint(toks[1], kPidMin, kPidMax, pid)) {
        line = "ERR ARGS";
        return false;
    }
    if (!parse_uint(toks[2], 0, kPidMax, index)) {
        line = "ERR ARGS";
        return false;
    }
    Palette *pal = store.get(pid);
    if (pal == nullptr) {
        line = "ERR NOENT";
        return false;
    }
    if (index >= static_cast<int>(pal->colors.size())) {
        line = "ERR RANGE";
        return false;
    }
    Color copy = pal->colors[index];
    pal->colors.insert(pal->colors.begin() + index + 1, copy);
    line = "OK DUP " + std::to_string(pid) + " " + std::to_string(index + 1);
    return true;
}

bool mut_dispatch(Store &store, const std::string &cmd,
                  const std::vector<std::string> &toks, std::string &line) {
    if (cmd == "PALETTE") {
        return mut_create(store, toks, line);
    }
    if (cmd == "ADD") {
        return mut_add(store, toks, line);
    }
    if (cmd == "DEL") {
        return mut_delete(store, toks, line);
    }
    if (cmd == "MOVE") {
        return mut_move(store, toks, line);
    }
    if (cmd == "DUP") {
        return mut_dup(store, toks, line);
    }
    line = "ERR CMD";
    return false;
}
