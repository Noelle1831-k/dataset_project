#include "../src/common.hpp"

using namespace std;
using namespace engine;

static string normalized_status(const Tokens& tokens) {
    if (!tokens.has("status")) {
        return "";
    }
    string status = tokens.values.at("status");
    for (char& ch : status) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    if (status != WEAK && status != FAIR && status != STRONG &&
        status != EXPIRED) {
        fail("ARG");
    }
    return status;
}

struct FilterArgs {
    string ident;
    string service;
    string status;
    i64 low = 0;
    i64 high = 10000;
    bool has_ident = false;
    bool has_service = false;
};

static FilterArgs decode_filter(const Tokens& tokens) {
    require_keys(tokens, {}, {"id", "service", "status", "min", "max"});
    FilterArgs args;
    if (tokens.has("id")) {
        args.ident = tokens.values.at("id");
        args.has_ident = true;
        if (!valid_label(args.ident, 32)) {
            fail("ARG");
        }
    }
    if (tokens.has("service")) {
        args.service = tokens.values.at("service");
        args.has_service = true;
        if (!valid_label(args.service, 24)) {
            fail("ARG");
        }
    }
    if (tokens.has("min")) {
        args.low = int_field(tokens, "min", 0, 10000);
    }
    if (tokens.has("max")) {
        args.high = int_field(tokens, "max", 0, 10000);
    }
    if (args.low > args.high) {
        fail("RANGE");
    }
    args.status = normalized_status(tokens);
    return args;
}

SearchTools::SearchTools(Registry& registry) : registry_(registry) {}

vector<string> SearchTools::filter(const Tokens& tokens) {
    FilterArgs args = decode_filter(tokens);
    vector<Record> matches;
    for (const Record& row : registry_.active_rows()) {
        if (args.has_ident && row.ident != args.ident) {
            continue;
        }
        if (args.has_service && row.service != args.service) {
            continue;
        }
        if (!args.status.empty() && row.status != args.status) {
            continue;
        }
        if (row.score < args.low || row.score > args.high) {
            continue;
        }
        matches.push_back(row);
    }
    vector<string> lines{"COUNT " + to_string(matches.size())};
    for (const Record& row : matches) {
        lines.push_back(format_record(row));
    }
    return lines;
}

vector<string> SearchTools::leaderboard(const Tokens& tokens) {
    require_keys(tokens, {}, {"k", "min", "status"});
    i64 k = tokens.has("k") ? int_field(tokens, "k", 1, 100) : 5;
    i64 low = tokens.has("min") ? int_field(tokens, "min", 0, 10000) : 0;
    string status = normalized_status(tokens);
    vector<Record> rows;
    for (const Record& row : registry_.active_rows()) {
        if (row.score < low) {
            continue;
        }
        if (!status.empty() && row.status != status) {
            continue;
        }
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), [](const Record& left, const Record& right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.age != right.age) {
            return left.age < right.age;
        }
        return left.ident < right.ident;
    });
    if (static_cast<i64>(rows.size()) > k) {
        rows.resize(static_cast<size_t>(k));
    }
    vector<string> lines{"TOP " + to_string(rows.size())};
    for (size_t index = 0; index < rows.size(); ++index) {
        lines.push_back(format_rank(static_cast<i64>(index) + 1, rows[index]));
    }
    return lines;
}
