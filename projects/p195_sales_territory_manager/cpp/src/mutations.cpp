#include "app.hpp"

namespace mut {

static std::vector<std::string> fail(const std::string &code) {
    return std::vector<std::string>(1, "ERR " + code);
}

static std::vector<std::string> okay(const std::string &text) {
    return std::vector<std::string>(1, text);
}

static void commit(Store &st, History &h) {
    hist::push(h, store::snapshot(st));
}

std::vector<std::string> add_rep(Store &st, History &h, const std::string &rest) {
    std::vector<std::string> fields;
    std::string tail;
    prs::split_fields(rest, 1, fields, tail);
    if (static_cast<int>(fields.size()) != 1) {
        return fail("ARGS");
    }
    const std::string &rid = fields[0];
    if (!prs::valid_id(rid)) {
        return fail("SYNTAX");
    }
    if (!prs::valid_name(tail)) {
        return fail("ARGS");
    }
    if (store::find_rep(st, rid) != nullptr) {
        return fail("DUP");
    }
    commit(st, h);
    store::add_rep(st, rid, tail);
    return okay("OK REP " + rid);
}

std::vector<std::string> add_terr(Store &st, History &h, const std::string &rest) {
    std::vector<std::string> fields;
    std::string tail;
    prs::split_fields(rest, 3, fields, tail);
    if (static_cast<int>(fields.size()) != 3) {
        return fail("ARGS");
    }
    const std::string &tid = fields[0];
    const std::string &region = fields[2];
    long long quota = 0;
    bool quota_ok = prs::parse_non_negative(fields[1], quota);
    if (!prs::valid_id(tid)) {
        return fail("SYNTAX");
    }
    if (!quota_ok || !prs::valid_region(region)) {
        return fail("ARGS");
    }
    if (!prs::valid_name(tail)) {
        return fail("ARGS");
    }
    if (store::find_terr(st, tid) != nullptr) {
        return fail("DUP");
    }
    commit(st, h);
    store::add_terr(st, tid, tail, quota, region);
    return okay("OK TERR " + tid);
}

std::vector<std::string> assign(Store &st, History &h, const std::string &rest) {
    std::vector<std::string> fields;
    std::string tail;
    prs::split_fields(rest, 2, fields, tail);
    if (static_cast<int>(fields.size()) != 2 || !tail.empty()) {
        return fail("ARGS");
    }
    Terr *terr = store::find_terr(st, fields[0]);
    if (terr == nullptr) {
        return fail("NOENT");
    }
    Rep *rep = store::find_rep(st, fields[1]);
    if (rep == nullptr) {
        return fail("NOENT");
    }
    if (!rep->active) {
        return fail("INACTIVE");
    }
    if (!terr->rep.empty()) {
        return fail("CONFLICT");
    }
    commit(st, h);
    terr->rep = rep->rid;
    return okay("OK ASSIGN " + terr->tid + " " + rep->rid);
}

std::vector<std::string> record(Store &st, History &h, const std::string &rest) {
    std::vector<std::string> fields;
    std::string tail;
    prs::split_fields(rest, 2, fields, tail);
    if (static_cast<int>(fields.size()) != 2 || !tail.empty()) {
        return fail("ARGS");
    }
    Terr *terr = store::find_terr(st, fields[0]);
    if (terr == nullptr) {
        return fail("NOENT");
    }
    long long amount = 0;
    if (!prs::parse_int(fields[1], amount)) {
        return fail("ARGS");
    }
    long long total = terr->sales + amount;
    if (total < 0 || total > MAX_SALES) {
        return fail("DOMAIN");
    }
    commit(st, h);
    terr->sales = total;
    return okay("OK RECORD " + terr->tid + " " + std::to_string(total));
}

std::vector<std::string> unassign(Store &st, History &h, const std::string &rest) {
    std::vector<std::string> fields;
    std::string tail;
    prs::split_fields(rest, 1, fields, tail);
    if (static_cast<int>(fields.size()) != 1 || !tail.empty()) {
        return fail("ARGS");
    }
    Terr *terr = store::find_terr(st, fields[0]);
    if (terr == nullptr || terr->rep.empty()) {
        return fail("NOENT");
    }
    commit(st, h);
    terr->rep.clear();
    return okay("OK UNASSIGN " + terr->tid);
}

std::vector<std::string> set_active(Store &st, History &h, const std::string &rest) {
    std::vector<std::string> fields;
    std::string tail;
    prs::split_fields(rest, 2, fields, tail);
    if (static_cast<int>(fields.size()) != 2 || !tail.empty()) {
        return fail("ARGS");
    }
    Rep *rep = store::find_rep(st, fields[0]);
    if (rep == nullptr) {
        return fail("NOENT");
    }
    long long flag = 0;
    if (!prs::parse_non_negative(fields[1], flag) || flag > 1) {
        return fail("DOMAIN");
    }
    if (flag == 0 && rep->active) {
        std::vector<Terr *> held = store::assigned_terrs(st, rep->rid);
        if (!held.empty()) {
            return fail("CONFLICT");
        }
    }
    commit(st, h);
    rep->active = flag == 1;
    return okay("OK ACTIVE " + rep->rid + " " + std::to_string(flag));
}

std::vector<std::string> del_rep(Store &st, History &h, const std::string &rest) {
    std::vector<std::string> fields;
    std::string tail;
    prs::split_fields(rest, 1, fields, tail);
    if (static_cast<int>(fields.size()) != 1 || !tail.empty()) {
        return fail("ARGS");
    }
    Rep *rep = store::find_rep(st, fields[0]);
    if (rep == nullptr) {
        return fail("NOENT");
    }
    std::vector<Terr *> held = store::assigned_terrs(st, rep->rid);
    if (!held.empty()) {
        return fail("CONFLICT");
    }
    std::string rid = rep->rid;
    commit(st, h);
    store::drop_rep(st, rid);
    return okay("OK DEL " + rid);
}

}
