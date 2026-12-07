#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool read_ident(const Request &request, const char *key, string &out) {
    const string *value = request.find(key);
    if (value == nullptr || !valid_ident(*value)) {
        return false;
    }
    out = *value;
    return true;
}

bool read_int(const Request &request, const char *key, i64 low, i64 high, i64 &out) {
    const string *value = request.find(key);
    if (value == nullptr) {
        return false;
    }
    return decode_int(*value, low, high, out);
}

string lowered(const string &text) {
    string out = text;
    for (size_t i = 0; i < out.size(); ++i) {
        out[i] = static_cast<char>(tolower(static_cast<unsigned char>(out[i])));
    }
    return out;
}

vector<string> handle_filter(Registry &registry, const Request &request) {
    static const vector<string> allowed = {"book", "status", "tag", "min",
                                          "max", "sort", "order", "limit"};
    for (size_t i = 0; i < request.pairs.size(); ++i) {
        if (find(allowed.begin(), allowed.end(), request.pairs[i].first) == allowed.end()) {
            return {"ERR KEY"};
        }
    }
    Query query;
    if (request.has("book")) {
        const string *value = request.find("book");
        if (value == nullptr || !valid_ident(*value)) {
            return {"ERR ARG"};
        }
        query.book = *value;
    }
    if (request.has("status")) {
        string status;
        if (!status_of(*request.find("status"), status)) {
            return {"ERR ARG"};
        }
        query.status = status;
    }
    if (request.has("tag") && !decode_tags(*request.find("tag"), query.tags)) {
        return {"ERR ARG"};
    }
    if (request.has("min") && !read_int(request, "min", 0, kMaxWords, query.min_words)) {
        return {"ERR ARG"};
    }
    if (request.has("max") && !read_int(request, "max", 0, kMaxWords, query.max_words)) {
        return {"ERR ARG"};
    }
    if (request.has("sort")) {
        query.sort = lowered(*request.find("sort"));
        if (query.sort != "id" && query.sort != "words"
            && query.sort != "title" && query.sort != "rev") {
            return {"ERR ARG"};
        }
    }
    if (request.has("order")) {
        query.order = lowered(*request.find("order"));
        if (query.order != "asc" && query.order != "desc") {
            return {"ERR ARG"};
        }
    }
    if (request.has("limit")) {
        i64 limit = 0;
        if (!read_int(request, "limit", 1, kMaxLimit, limit)) {
            return {"ERR ARG"};
        }
        query.limit = static_cast<int>(limit);
    }
    const vector<Note> matched = scan(registry.all_notes(), query);
    vector<Note> ordered = matched;
    order_notes(ordered, query.sort, query.order == "desc");
    const size_t take = min(ordered.size(), static_cast<size_t>(query.limit));
    const vector<Note> shown(ordered.begin(), ordered.begin() + static_cast<long>(take));
    const Stats stats = summarize(matched);
    vector<string> lines;
    lines.push_back(header("FILTER", {
        {"count", static_cast<i64>(matched.size())},
        {"shown", static_cast<i64>(shown.size())},
        {"mean", stats.mean},
        {"median", stats.median},
        {"p90", stats.p90},
    }));
    for (size_t i = 0; i < shown.size(); ++i) {
        lines.push_back(note_line(shown[i]));
    }
    return lines;
}

vector<string> handle_leaderboard(Registry &registry, const Request &request) {
    static const vector<string> allowed = {"k", "book", "status"};
    for (size_t i = 0; i < request.pairs.size(); ++i) {
        if (find(allowed.begin(), allowed.end(), request.pairs[i].first) == allowed.end()) {
            return {"ERR KEY"};
        }
    }
    if (!request.has("k")) {
        return {"ERR ARG"};
    }
    i64 count = 0;
    if (!read_int(request, "k", 1, kMaxLimit, count)) {
        return {"ERR ARG"};
    }
    Query query;
    if (request.has("book") && !read_ident(request, "book", query.book.emplace())) {
        return {"ERR ARG"};
    }
    if (request.has("status")) {
        string status;
        if (!status_of(*request.find("status"), status)) {
            return {"ERR ARG"};
        }
        query.status = status;
    }
    const vector<Note> candidates = scan(registry.all_notes(), query);
    const Stats stats = summarize(candidates);
    const vector<Note> picks = rank_notes(candidates, static_cast<int>(count));
    vector<string> lines;
    lines.push_back(header("LEADERBOARD", {
        {"count", static_cast<i64>(picks.size())},
        {"scanned", static_cast<i64>(candidates.size())},
        {"mean", stats.mean},
        {"median", stats.median},
        {"p90", stats.p90},
    }));
    for (size_t i = 0; i < picks.size(); ++i) {
        lines.push_back("RANK " + to_string(i + 1) + " id=" + picks[i].nid
                        + " words=" + to_string(picks[i].words)
                        + " tags=" + tag_text(picks[i]));
    }
    return lines;
}

vector<string> dispatch(Registry &registry, OperationEngine &engine, const Request &request) {
    if (request.verb == "REGISTER") {
        return engine.register_note(request);
    }
    if (request.verb == "UPDATE") {
        return engine.update(request);
    }
    if (request.verb == "ARCHIVE") {
        return engine.archive(request);
    }
    if (request.verb == "RESTORE") {
        return engine.restore(request);
    }
    if (request.verb == "ROLLBACK") {
        return engine.rollback(request);
    }
    if (request.verb == "FILTER") {
        return handle_filter(registry, request);
    }
    if (request.verb == "LEADERBOARD") {
        return handle_leaderboard(registry, request);
    }
    return {"ERR CMD"};
}

}  // namespace

int engine::run_cli(istream &in) {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    OperationEngine operations(registry, journal);
    string line;
    while (getline(in, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) {
            continue;
        }
        Request request;
        string error;
        if (!parse_line(line, request, error)) {
            cout << error << "\n";
            continue;
        }
        if (request.verb == "EXIT" || request.verb == "QUIT") {
            break;
        }
        const vector<string> lines = dispatch(registry, operations, request);
        for (size_t i = 0; i < lines.size(); ++i) {
            cout << lines[i] << "\n";
        }
    }
    return 0;
}

int main() {
    return engine::run_cli(cin);
}
