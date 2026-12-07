#include "app.hpp"

namespace th {

static std::vector<std::string> fail(const char *code) {
    std::vector<std::string> lines;
    lines.push_back(std::string("ERR ") + code);
    return lines;
}

static std::vector<std::string> okay(const char *verb, int eid) {
    std::vector<std::string> lines;
    lines.push_back(std::string("OK ") + verb + " " + std::to_string(eid));
    return lines;
}

std::vector<std::string> cmd_add(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 5) {
        return fail("E_CMD");
    }
    int eid = 0;
    if (!parse_integer(args[0], 1, ID_MAX, eid)) {
        return fail("E_ID");
    }
    const std::string &host = args[1];
    if (!valid_host(host)) {
        return fail("E_HOST");
    }
    const std::string &cat = args[2];
    if (!valid_category(cat)) {
        return fail("E_CAT");
    }
    int score = 0;
    if (!parse_integer(args[3], SCORE_MIN, SCORE_MAX, score)) {
        return fail("E_SCORE");
    }
    int ts = 0;
    if (!parse_integer(args[4], 0, TS_MAX, ts)) {
        return fail("E_TS");
    }
    if (has_event(store, eid)) {
        return fail("E_DUP");
    }
    Event event(eid, host, cat, score, ts);
    insert_event(store, event);
    record(store, false, event);
    return okay("ADD", eid);
}

std::vector<std::string> cmd_update(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return fail("E_CMD");
    }
    int eid = 0;
    if (!parse_integer(args[0], 1, ID_MAX, eid)) {
        return fail("E_ID");
    }
    Event *existing = find_event(store, eid);
    if (existing == nullptr) {
        return fail("E_NOENT");
    }
    const std::string &field = args[1];
    const std::string &raw = args[2];
    Event fresh = *existing;
    if (field == "score") {
        int value = 0;
        if (!parse_integer(raw, SCORE_MIN, SCORE_MAX, value)) {
            return fail("E_SCORE");
        }
        fresh.score = value;
    } else if (field == "ts") {
        int value = 0;
        if (!parse_integer(raw, 0, TS_MAX, value)) {
            return fail("E_TS");
        }
        fresh.ts = value;
    } else if (field == "host") {
        if (!valid_host(raw)) {
            return fail("E_HOST");
        }
        fresh.host = raw;
    } else if (field == "cat") {
        if (!valid_category(raw)) {
            return fail("E_CAT");
        }
        fresh.cat = raw;
    } else {
        return fail("E_FIELD");
    }
    record(store, true, *existing);
    *existing = fresh;
    store.revision += 1;
    return okay("UPDATE", eid);
}

std::vector<std::string> cmd_del(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return fail("E_CMD");
    }
    int eid = 0;
    if (!parse_integer(args[0], 1, ID_MAX, eid)) {
        return fail("E_ID");
    }
    Event *existing = find_event(store, eid);
    if (existing == nullptr) {
        return fail("E_NOENT");
    }
    record(store, true, *existing);
    remove_event(store, eid);
    return okay("DEL", eid);
}

}  // namespace th
