#include "app.hpp"

std::string format_record(const Record &rec) {
    std::string text = "REC " + std::to_string(rec.id);
    text += " " + rec.rep;
    text += " " + rec.region;
    text += " " + std::to_string(rec.amount);
    text += " " + std::to_string(rec.units);
    return text;
}

void query_get(Store &store, const std::vector<std::string> &tokens, std::vector<std::string> &out) {
    expect_argc(tokens, 2);
    int rid = parse_id(tokens[1]);
    Record rec = require_record(store, rid);
    out.push_back(format_record(rec));
}

bool record_matches(const Record &rec, bool has_region, const std::string &region,
                    bool has_range, int low, int high) {
    if (has_region && rec.region != region) {
        return false;
    }
    if (has_range && rec.amount < low) {
        return false;
    }
    if (has_range && rec.amount > high) {
        return false;
    }
    return true;
}

void query_list(Store &store, const std::vector<std::string> &tokens, std::vector<std::string> &out) {
    std::size_t n = expect_range(tokens, 1, 4);
    bool has_region = false;
    bool has_range = false;
    std::string region;
    int low = 0;
    int high = 0;
    if (n >= 2) {
        region = parse_region(tokens[1]);
        has_region = true;
    }
    if (n == 3) {
        fail("SYNTAX");
    }
    if (n == 4) {
        low = parse_int(tokens[2], 0, AMOUNT_MAX);
        high = parse_int(tokens[3], 0, AMOUNT_MAX);
        if (low > high) {
            fail("RANGE");
        }
        has_range = true;
    }
    std::vector<int> ids = sorted_ids(store);
    std::vector<std::string> body;
    for (std::size_t i = 0; i < ids.size(); i += 1) {
        Record rec = require_record(store, ids[i]);
        if (!record_matches(rec, has_region, region, has_range, low, high)) {
            continue;
        }
        body.push_back(format_record(rec));
    }
    out.push_back("LIST " + std::to_string(body.size()));
    for (std::size_t i = 0; i < body.size(); i += 1) {
        out.push_back(body[i]);
    }
}
