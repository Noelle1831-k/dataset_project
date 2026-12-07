#include "app.hpp"

void cmd_init(Store &store, History &hist, const std::vector<std::string> &args,
              std::vector<std::string> &out) {
    if (args.size() != 1 || !is_int_tok(args[0])) {
        out.push_back("ERR INIT");
        return;
    }
    long long budget = to_int_tok(args[0]);
    if (!in_range_ll(budget, 1, 100000)) {
        out.push_back("ERR INIT");
        return;
    }
    store.reset(budget);
    hist.clear();
    out.push_back("OK INIT " + std::to_string(budget));
}

void cmd_create(Store &store, History &hist, const std::vector<std::string> &args,
                std::vector<std::string> &out) {
    if (args.size() != 4) {
        out.push_back("ERR ARGS");
        return;
    }
    if (!is_word_tok(args[0], 16) || !is_word_tok(args[1], 16)) {
        out.push_back("ERR ARGS");
        return;
    }
    if (race_index(args[2]) < 0 || class_index(args[3]) < 0) {
        out.push_back("ERR ARGS");
        return;
    }
    if (store.lookup(args[0]) != NULL) {
        out.push_back("ERR DUPLICATE");
        return;
    }
    Character ch(args[0], args[1], args[2], args[3]);
    store.add(ch);
    Frame frame;
    frame.op = "CREATE";
    frame.cid = args[0];
    hist.push(frame);
    out.push_back("OK CREATE " + args[0]);
}

void cmd_set(Store &store, History &hist, const std::vector<std::string> &args,
             std::vector<std::string> &out) {
    if (args.size() != 3) {
        out.push_back("ERR ARGS");
        return;
    }
    if (!is_word_tok(args[0], 16)) {
        out.push_back("ERR ARGS");
        return;
    }
    int idx = attr_index(args[1]);
    if (idx < 0) {
        out.push_back("ERR VALUE");
        return;
    }
    if (!is_int_tok(args[2])) {
        out.push_back("ERR VALUE");
        return;
    }
    long long value = to_int_tok(args[2]);
    if (!in_range_ll(value, 1, 999)) {
        out.push_back("ERR VALUE");
        return;
    }
    Character *ch = store.lookup(args[0]);
    if (ch == NULL) {
        out.push_back("ERR NOTFOUND");
        return;
    }
    int prev = *attr_slot(*ch, idx);
    if (prev == (int)value) {
        out.push_back("OK SET " + args[0] + " " + args[1] + " "
                      + std::to_string(value));
        return;
    }
    *attr_slot(*ch, idx) = (int)value;
    Frame frame;
    frame.op = "SET";
    frame.cid = args[0];
    frame.attr = args[1];
    frame.prev = prev;
    hist.push(frame);
    out.push_back("OK SET " + args[0] + " " + args[1] + " "
                  + std::to_string(value));
}

void cmd_equip(Store &store, History &hist, const std::vector<std::string> &args,
               std::vector<std::string> &out) {
    if (args.size() != 2) {
        out.push_back("ERR ARGS");
        return;
    }
    if (!is_word_tok(args[0], 16) || !is_word_tok(args[1], 12)) {
        out.push_back("ERR ARGS");
        return;
    }
    Character *ch = store.lookup(args[0]);
    if (ch == NULL) {
        out.push_back("ERR NOTFOUND");
        return;
    }
    if ((int)ch->equipped.size() >= 4) {
        out.push_back("ERR FULL");
        return;
    }
    for (size_t i = 0; i < ch->equipped.size(); i += 1) {
        if (ch->equipped[i] == args[1]) {
            out.push_back("ERR DUPLICATE");
            return;
        }
    }
    ch->equipped.push_back(args[1]);
    Frame frame;
    frame.op = "EQUIP";
    frame.cid = args[0];
    frame.item = args[1];
    hist.push(frame);
    out.push_back("OK EQUIP " + args[0] + " " + args[1]);
}

void cmd_levelup(Store &store, History &hist, const std::vector<std::string> &args,
                 std::vector<std::string> &out) {
    if (args.size() != 2) {
        out.push_back("ERR ARGS");
        return;
    }
    if (!is_word_tok(args[0], 16) || !is_int_tok(args[1])) {
        out.push_back("ERR ARGS");
        return;
    }
    long long n = to_int_tok(args[1]);
    if (!in_range_ll(n, 1, 20)) {
        out.push_back("ERR RANGE");
        return;
    }
    Character *ch = store.lookup(args[0]);
    if (ch == NULL) {
        out.push_back("ERR NOTFOUND");
        return;
    }
    long long cost = n * 3;
    if (cost > store.points) {
        out.push_back("ERR POINTS");
        return;
    }
    ch->level = ch->level + (int)n;
    store.points = store.points - cost;
    Frame frame;
    frame.op = "LEVELUP";
    frame.cid = args[0];
    frame.count = (int)n;
    hist.push(frame);
    out.push_back("OK LEVELUP " + args[0] + " " + std::to_string(ch->level)
                  + " " + std::to_string(store.points));
}

void cmd_del(Store &store, History &hist, const std::vector<std::string> &args,
             std::vector<std::string> &out) {
    if (args.size() != 1) {
        out.push_back("ERR ARGS");
        return;
    }
    if (!is_word_tok(args[0], 16)) {
        out.push_back("ERR ARGS");
        return;
    }
    Character *ch = store.lookup(args[0]);
    if (ch == NULL) {
        out.push_back("ERR NOTFOUND");
        return;
    }
    std::map<std::string, int>::iterator it = store.index.find(args[0]);
    if (it == store.index.end()) {
        out.push_back("ERR NOTFOUND");
        return;
    }
    Frame frame;
    frame.op = "DEL";
    frame.cid = args[0];
    frame.pos = it->second;
    frame.snap = *ch;
    frame.has_snap = true;
    store.remove(args[0], NULL);
    hist.push(frame);
    out.push_back("OK DEL " + args[0]);
}
