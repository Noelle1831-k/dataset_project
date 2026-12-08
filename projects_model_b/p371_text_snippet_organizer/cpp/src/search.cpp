#include "common.hpp"

using namespace std;
using namespace engine;

static string lower_copy(const string &value) {
    string result = value;
    for (char &ch : result) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return result;
}

static int compare_items(const Snippet &left, const Snippet &right,
                         const string &field, const string &order) {
    int primary = 0;
    if (field == "score") {
        if (left.score != right.score) {
            primary = left.score < right.score ? -1 : 1;
        }
    } else if (field == "len") {
        if (left.body.size() != right.body.size()) {
            primary = left.body.size() < right.body.size() ? -1 : 1;
        }
    } else if (field == "title") {
        if (left.title != right.title) {
            primary = left.title < right.title ? -1 : 1;
        }
    } else if (left.id != right.id) {
        primary = left.id < right.id ? -1 : 1;
    }
    if (primary != 0) {
        return order == "asc" ? primary : -primary;
    }
    if (left.id == right.id) {
        return 0;
    }
    return left.id < right.id ? -1 : 1;
}

vector<string> engine::run_search(
    const vector<Snippet> &items,
    const unordered_map<string, string> &args) {
    require_keys(args, {}, {"tag", "term", "min_len", "max_len", "sort",
                            "order", "limit"});
    i64 min_len = parse_int(args, "min_len", 0, 0, 1000);
    i64 max_len = parse_int(args, "max_len", 1000, 0, 1000);
    i64 limit = parse_int(args, "limit", 20, 0, 100);
    if (min_len > max_len) {
        throw CommandError(Status::BadArg);
    }
    string field = has_key(args, "sort") ? lower_copy(args.at("sort")) : "score";
    if (field != "score" && field != "id" && field != "title" && field != "len") {
        throw CommandError(Status::BadArg);
    }
    string order = has_key(args, "order") ? lower_copy(args.at("order")) : "desc";
    if (order != "asc" && order != "desc") {
        throw CommandError(Status::BadArg);
    }
    string tag;
    bool filtered_tag = has_key(args, "tag");
    if (filtered_tag) {
        vector<string> tags = normalize_tags(args.at("tag"));
        if (tags.size() != 1) {
            throw CommandError(Status::BadArg);
        }
        tag = tags[0];
    }
    string term;
    if (has_key(args, "term")) {
        term = lower_copy(token_text(args.at("term"), 1, 24));
    }
    vector<Snippet> rows;
    for (const Snippet &item : items) {
        i64 length = static_cast<i64>(item.body.size());
        if (length < min_len || length > max_len) {
            continue;
        }
        if (filtered_tag && find(item.tags.begin(), item.tags.end(), tag) ==
                            item.tags.end()) {
            continue;
        }
        if (!term.empty()) {
            string haystack = lower_copy(item.title + " " + item.body + " " +
                                         item.desc);
            if (haystack.find(term) == string::npos) {
                continue;
            }
        }
        rows.push_back(item);
    }
    sort(rows.begin(), rows.end(), [&](const Snippet &left, const Snippet &right) {
        return compare_items(left, right, field, order) < 0;
    });
    vector<string> lines;
    size_t chosen = min(static_cast<size_t>(limit), rows.size());
    lines.push_back("RESULT " + to_string(chosen));
    for (size_t index = 0; index < chosen; ++index) {
        const Snippet &item = rows[index];
        ostringstream line;
        line << "ITEM " << item.id << "|" << item.score << "|"
             << item.body.size() << "|" << item.tags_text() << "|" << item.title;
        lines.push_back(line.str());
    }
    return lines;
}
