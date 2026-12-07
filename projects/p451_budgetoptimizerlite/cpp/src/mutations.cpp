#include "app.hpp"

std::string add_entry(Store &st, const std::vector<std::string> &tokens) {
    if (tokens.size() < 5 || tokens.size() > 7) {
        return "ERR SYNTAX";
    }
    std::string eid;
    std::string code = parse_id_tok(tokens[1], eid);
    if (!code.empty()) {
        return "ERR " + code;
    }
    std::string kind;
    code = parse_kind_tok(tokens[2], kind);
    if (!code.empty()) {
        return "ERR " + code;
    }
    int amount = 0;
    code = parse_amount_tok(tokens[3], amount);
    if (!code.empty()) {
        return "ERR " + code;
    }
    std::string cat;
    code = parse_cat_tok(tokens[4], cat);
    if (!code.empty()) {
        return "ERR " + code;
    }
    int goal = 0;
    int prio = 50;
    if (tokens.size() >= 6) {
        code = parse_amount_tok(tokens[5], goal);
        if (!code.empty()) {
            return "ERR " + code;
        }
    }
    if (tokens.size() == 7) {
        code = parse_prio_tok(tokens[6], prio);
        if (!code.empty()) {
            return "ERR " + code;
        }
    }
    if (st.has(eid)) {
        return "ERR DUP";
    }
    Entry entry(eid, kind, amount, cat, goal, prio);
    st.insert(entry);
    Record rec;
    rec.op = 0;
    rec.eid = eid;
    st.push_history(rec);
    char buf[64];
    std::snprintf(buf, sizeof(buf), "OK ADD %s %d", eid.c_str(), st.count());
    return std::string(buf);
}

static std::string apply_field(Entry &target, const std::string &field,
                               const std::string &raw) {
    std::string code;
    if (field == "kind") {
        std::string kind;
        code = parse_kind_tok(raw, kind);
        if (!code.empty()) {
            return code;
        }
        target.kind = kind;
        return "";
    }
    if (field == "amount" || field == "goal") {
        int value = 0;
        code = parse_amount_tok(raw, value);
        if (!code.empty()) {
            return code;
        }
        if (field == "amount") {
            target.amount = value;
        } else {
            target.goal = value;
        }
        return "";
    }
    if (field == "prio") {
        int value = 0;
        code = parse_prio_tok(raw, value);
        if (!code.empty()) {
            return code;
        }
        target.prio = value;
        return "";
    }
    if (field == "cat") {
        std::string cat;
        code = parse_cat_tok(raw, cat);
        if (!code.empty()) {
            return code;
        }
        target.cat = cat;
        return "";
    }
    return "FIELD";
}

std::string set_field(Store &st, const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return "ERR SYNTAX";
    }
    std::string eid;
    std::string code = parse_id_tok(tokens[1], eid);
    if (!code.empty()) {
        return "ERR " + code;
    }
    if (!st.has(eid)) {
        return "ERR MISSING";
    }
    std::string field = tokens[2];
    for (int i = 0; i < static_cast<int>(field.size()); i += 1) {
        if (field[i] >= 'A' && field[i] <= 'Z') {
            field[i] = static_cast<char>(field[i] - 'A' + 'a');
        }
    }
    Entry *target = st.find(eid);
    Entry before = *target;
    std::string err = apply_field(*target, field, tokens[3]);
    if (err == "FIELD") {
        return "ERR FIELD";
    }
    if (!err.empty()) {
        return "ERR " + err;
    }
    Record rec;
    rec.op = 2;
    rec.eid = eid;
    rec.prev = before;
    st.seq += 1;
    st.push_history(rec);
    char buf[64];
    std::snprintf(buf, sizeof(buf), "OK SET %s %d", eid.c_str(), st.count());
    return std::string(buf);
}

std::string del_entry(Store &st, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR SYNTAX";
    }
    std::string eid;
    std::string code = parse_id_tok(tokens[1], eid);
    if (!code.empty()) {
        return "ERR " + code;
    }
    if (!st.has(eid)) {
        return "ERR MISSING";
    }
    Entry old;
    st.remove_entry(eid, old);
    Record rec;
    rec.op = 1;
    rec.eid = eid;
    rec.prev = old;
    st.push_history(rec);
    char buf[64];
    std::snprintf(buf, sizeof(buf), "OK DEL %s %d", eid.c_str(), st.count());
    return std::string(buf);
}
