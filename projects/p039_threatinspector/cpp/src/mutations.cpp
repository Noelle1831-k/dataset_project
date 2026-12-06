#include "app.hpp"

std::vector<std::string> cmd_add(const std::vector<std::string> &tokens,
                                 Store &st, History &hist) {
    if (!arity(tokens, 7)) {
        return error_line("ARG_COUNT");
    }
    std::string fid = parse_id(tokens[1]);
    if (fid.empty()) {
        return error_line("BAD_ID");
    }
    if (has_record(st, fid)) {
        return error_line("DUP_ID");
    }
    if (at_capacity(st)) {
        return error_line("CAPACITY");
    }
    std::string name = parse_name(tokens[2]);
    if (name.empty()) {
        return error_line("BAD_NAME");
    }
    int score = 0;
    if (!parse_int(tokens[3], 0, 100, score)) {
        return error_line("BAD_INT");
    }
    int size = 0;
    if (!parse_int(tokens[4], 0, 1000000, size)) {
        return error_line("BAD_INT");
    }
    std::string cls = parse_class(tokens[5]);
    if (cls.empty()) {
        return error_line("BAD_CLASS");
    }
    int flags = 0;
    if (!parse_flags(tokens[6], flags)) {
        return error_line("BAD_INT");
    }
    Rec rec = make_record(fid, name, score, size, cls, flags);
    insert_record(st, rec);
    Entry entry;
    entry.kind = "ADD";
    entry.id = fid;
    entry.snap = rec;
    push_entry(hist, entry);
    std::vector<std::string> lines;
    lines.push_back("OK ADD " + fid + " " + std::to_string(threat_of(rec)));
    return lines;
}

std::vector<std::string> cmd_update(const std::vector<std::string> &tokens,
                                    Store &st, History &hist) {
    if (!arity(tokens, 5)) {
        return error_line("ARG_COUNT");
    }
    std::string fid = parse_id(tokens[1]);
    if (fid.empty()) {
        return error_line("BAD_ID");
    }
    Rec *rec = find_record(st, fid);
    if (rec == NULL) {
        return error_line("NOT_FOUND");
    }
    int score = 0;
    if (!parse_int(tokens[2], 0, 100, score)) {
        return error_line("BAD_INT");
    }
    std::string cls = parse_class(tokens[3]);
    if (cls.empty()) {
        return error_line("BAD_CLASS");
    }
    int flags = 0;
    if (!parse_flags(tokens[4], flags)) {
        return error_line("BAD_INT");
    }
    Entry entry;
    entry.kind = "UPDATE";
    entry.id = fid;
    entry.snap = *rec;
    push_entry(hist, entry);
    rec->score = score;
    rec->cls = cls;
    rec->flags = flags;
    std::vector<std::string> lines;
    lines.push_back("OK UPDATE " + fid + " " + std::to_string(threat_of(*rec)));
    return lines;
}

std::vector<std::string> cmd_remove(const std::vector<std::string> &tokens,
                                    Store &st, History &hist) {
    if (!arity(tokens, 2)) {
        return error_line("ARG_COUNT");
    }
    std::string fid = parse_id(tokens[1]);
    if (fid.empty()) {
        return error_line("BAD_ID");
    }
    Rec *rec = find_record(st, fid);
    if (rec == NULL) {
        return error_line("NOT_FOUND");
    }
    Entry entry;
    entry.kind = "REMOVE";
    entry.id = fid;
    entry.snap = *rec;
    push_entry(hist, entry);
    erase_record(st, fid);
    std::vector<std::string> lines;
    lines.push_back("OK REMOVE " + fid);
    return lines;
}

std::vector<std::string> cmd_quarantine(const std::vector<std::string> &tokens,
                                        Store &st, History &hist) {
    if (!arity(tokens, 2)) {
        return error_line("ARG_COUNT");
    }
    std::string fid = parse_id(tokens[1]);
    if (fid.empty()) {
        return error_line("BAD_ID");
    }
    Rec *rec = find_record(st, fid);
    if (rec == NULL) {
        return error_line("NOT_FOUND");
    }
    if (rec->quarantined) {
        return error_line("ALREADY_QUAR");
    }
    int threat = threat_of(*rec);
    if (threat < 65) {
        return error_line("LOW_THREAT");
    }
    Entry entry;
    entry.kind = "QUARANTINE";
    entry.id = fid;
    entry.snap = *rec;
    push_entry(hist, entry);
    rec->quarantined = true;
    std::vector<std::string> lines;
    lines.push_back("OK QUARANTINE " + fid + " " + std::to_string(threat));
    return lines;
}
