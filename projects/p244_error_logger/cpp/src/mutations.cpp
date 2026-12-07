#include "app.hpp"

using namespace std;

static const long long MAX_TS = 4102444800LL;

static MutationOutcome fail_out(const string &code) {
    MutationOutcome out;
    out.err = code;
    out.id = 0;
    out.has_inverse = false;
    out.reply = "";
    return out;
}

static MutationOutcome ok_out(const string &action, int id, const string &reply) {
    MutationOutcome out;
    out.err = "";
    out.action = action;
    out.id = id;
    out.has_inverse = false;
    out.reply = reply;
    return out;
}

static string number_text(long long value) {
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "%lld", value);
    return string(buffer);
}

MutationOutcome mut_add(Store &store, const vector<string> &tokens) {
    if (tokens.size() < 7) {
        return fail_out("ARG");
    }
    int rid = 0;
    if (!parse_pos_id(tokens[1], rid)) {
        return fail_out("ID");
    }
    if (!valid_slug(tokens[2], 32)) {
        return fail_out("PROJ");
    }
    if (!valid_slug(tokens[3], 32)) {
        return fail_out("MOD");
    }
    if (severity_weight(tokens[4]) < 1) {
        return fail_out("SEV");
    }
    long long ts = 0;
    if (!parse_int_token(tokens[5], ts) || ts < 0 || ts > MAX_TS) {
        return fail_out("TS");
    }
    string msg;
    if (!parse_message(tokens, 6, msg)) {
        return fail_out("MSG");
    }
    if (store_has(store, rid)) {
        return fail_out("DUP");
    }
    if (store_is_full(store)) {
        return fail_out("FULL");
    }
    Record rec = make_record(rid, tokens[2], tokens[3], tokens[4], ts, msg);
    store_put(store, rec);
    MutationOutcome out = ok_out("ADD", rid, "OK " + number_text(rid));
    out.inv.op = "DEL";
    out.inv.id = rid;
    out.inv.ts = 0;
    out.inv.has_rec = false;
    out.has_inverse = true;
    return out;
}

MutationOutcome mut_update(Store &store, const vector<string> &tokens) {
    if (tokens.size() < 5) {
        return fail_out("ARG");
    }
    int rid = 0;
    if (!parse_pos_id(tokens[1], rid)) {
        return fail_out("ID");
    }
    if (severity_weight(tokens[2]) < 1) {
        return fail_out("SEV");
    }
    long long ts = 0;
    if (!parse_int_token(tokens[3], ts) || ts < 0 || ts > MAX_TS) {
        return fail_out("TS");
    }
    string msg;
    if (!parse_message(tokens, 4, msg)) {
        return fail_out("MSG");
    }
    Record *rec = store_get(store, rid);
    if (rec == NULL) {
        return fail_out("NOENT");
    }
    Inverse inv;
    inv.op = "FIELDS";
    inv.id = rid;
    inv.sev = rec->sev;
    inv.ts = rec->ts;
    inv.msg = rec->msg;
    inv.has_rec = false;
    rec->sev = tokens[2];
    rec->ts = ts;
    rec->msg = msg;
    MutationOutcome out = ok_out("UPDATE", rid, "OK " + number_text(rid));
    out.inv = inv;
    out.has_inverse = true;
    return out;
}

MutationOutcome mut_tag(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return fail_out("ARG");
    }
    int rid = 0;
    if (!parse_pos_id(tokens[1], rid)) {
        return fail_out("ID");
    }
    if (!valid_tag(tokens[2])) {
        return fail_out("TAG");
    }
    Record *rec = store_get(store, rid);
    if (rec == NULL) {
        return fail_out("NOENT");
    }
    for (size_t i = 0; i < rec->tags.size(); ++i) {
        if (rec->tags[i] == tokens[2]) {
            return ok_out("TAG", rid, "OK " + number_text(rid) + " " +
                                          number_text(static_cast<long long>(rec->tags.size())));
        }
    }
    if (rec->tags.size() >= 8) {
        return fail_out("CAP");
    }
    rec->tags.push_back(tokens[2]);
    MutationOutcome out = ok_out("TAG", rid, "OK " + number_text(rid) + " " +
                                          number_text(static_cast<long long>(rec->tags.size())));
    out.inv.op = "RMTAG";
    out.inv.id = rid;
    out.inv.tag = tokens[2];
    out.inv.has_rec = false;
    out.has_inverse = true;
    return out;
}

MutationOutcome mut_untag(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return fail_out("ARG");
    }
    int rid = 0;
    if (!parse_pos_id(tokens[1], rid)) {
        return fail_out("ID");
    }
    if (!valid_tag(tokens[2])) {
        return fail_out("TAG");
    }
    Record *rec = store_get(store, rid);
    if (rec == NULL) {
        return fail_out("NOENT");
    }
    size_t at = rec->tags.size();
    for (size_t i = 0; i < rec->tags.size(); ++i) {
        if (rec->tags[i] == tokens[2]) {
            at = i;
            break;
        }
    }
    if (at == rec->tags.size()) {
        return fail_out("NOENT");
    }
    rec->tags.erase(rec->tags.begin() + static_cast<long>(at));
    MutationOutcome out = ok_out("UNTAG", rid, "OK " + number_text(rid) + " " +
                                            number_text(static_cast<long long>(rec->tags.size())));
    out.inv.op = "ADDTAG";
    out.inv.id = rid;
    out.inv.tag = tokens[2];
    out.inv.has_rec = false;
    out.has_inverse = true;
    return out;
}

static MutationOutcome mut_status(Store &store, const vector<string> &tokens, const string &target) {
    if (tokens.size() != 2) {
        return fail_out("ARG");
    }
    int rid = 0;
    if (!parse_pos_id(tokens[1], rid)) {
        return fail_out("ID");
    }
    Record *rec = store_get(store, rid);
    if (rec == NULL) {
        return fail_out("NOENT");
    }
    if (rec->status == target) {
        return fail_out("STATE");
    }
    string old = rec->status;
    rec->status = target;
    string name = (target == "resolved") ? "RESOLVE" : "REOPEN";
    MutationOutcome out = ok_out(name, rid, "OK " + number_text(rid));
    out.inv.op = "STATUS";
    out.inv.id = rid;
    out.inv.status = old;
    out.inv.has_rec = false;
    out.has_inverse = true;
    return out;
}

MutationOutcome mut_resolve(Store &store, const vector<string> &tokens) {
    return mut_status(store, tokens, "resolved");
}

MutationOutcome mut_reopen(Store &store, const vector<string> &tokens) {
    return mut_status(store, tokens, "open");
}

MutationOutcome mut_del(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return fail_out("ARG");
    }
    int rid = 0;
    if (!parse_pos_id(tokens[1], rid)) {
        return fail_out("ID");
    }
    Record rec;
    if (!store_drop(store, rid, rec)) {
        return fail_out("NOENT");
    }
    MutationOutcome out = ok_out("DEL", rid, "OK " + number_text(rid));
    out.inv.op = "RESTORE";
    out.inv.id = rid;
    out.inv.rec = rec;
    out.inv.has_rec = true;
    out.has_inverse = true;
    return out;
}
