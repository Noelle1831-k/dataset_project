#include "common.hpp"

#include <algorithm>
#include <map>
#include <set>

using namespace std;

namespace engine {

static const set<string> fields = {
    "id", "bpm", "duration", "style", "color", "zoom", "score",
    "peak", "energy", "complexity", "band", "low", "mid", "high"};
static const set<string> text_fields = {"id", "style", "color", "band"};

Query srch_parse_query(const vector<string> &args) {
    if (args.empty()) throw CliError("ARG");
    Predicate predicate = lex_predicate(args[0]);
    if (fields.count(predicate.field) == 0) throw CliError("ARG");
    vector<string> rest(args.begin() + 1, args.end());
    vector<Pair> pairs = lex_assignments(rest);
    std::map<string, string> modifiers;
    for (const Pair &pair : pairs) {
        if (pair.key != "limit" && pair.key != "sort" && pair.key != "order") {
            throw CliError("ARG");
        }
        modifiers[pair.key] = pair.value;
    }
    i64 limit = lex_int(modifiers.count("limit") ? modifiers["limit"] : "0", 0, 100);
    string sort_field = modifiers.count("sort") ? modifiers["sort"] : "id";
    if (fields.count(sort_field) == 0) throw CliError("ARG");
    string order = modifiers.count("order") ? modifiers["order"] : "asc";
    if (order != "asc" && order != "desc") throw CliError("ARG");
    Query query;
    query.field = predicate.field;
    query.op = predicate.op;
    query.sort = sort_field;
    query.order = order;
    query.limit = limit;
    if (text_fields.count(query.field)) {
        if (query.op != "==" && query.op != "!=") throw CliError("ARG");
        query.text = predicate.value;
    } else {
        query.value = lex_int(predicate.value, -1000000000, 1000000000);
    }
    return query;
}

bool srch_matches(const View &view, const Query &query) {
    bool equal = false;
    if (query.field == "id") {
        equal = view.id == query.text;
    } else if (query.field == "style") {
        equal = view.style == query.text;
    } else if (query.field == "color") {
        equal = view.color == query.text;
    } else if (query.field == "band") {
        equal = view.band == query.text;
    } else {
        i64 left = 0;
        if (query.field == "bpm") left = view.bpm;
        else if (query.field == "duration") left = view.duration;
        else if (query.field == "zoom") left = view.zoom;
        else if (query.field == "score") left = view.score;
        else if (query.field == "peak") left = view.peak;
        else if (query.field == "energy") left = view.energy;
        else if (query.field == "complexity") left = view.complexity;
        else if (query.field == "low") left = view.low;
        else if (query.field == "mid") left = view.mid;
        else left = view.high;
        if (query.op == "==") return left == query.value;
        if (query.op == "!=") return left != query.value;
        if (query.op == "<") return left < query.value;
        if (query.op == "<=") return left <= query.value;
        if (query.op == ">") return left > query.value;
        return left >= query.value;
    }
    return query.op == "==" ? equal : !equal;
}

static int compare_primary(const View &left, const View &right,
                           const string &field) {
    if (field == "id") return left.id < right.id ? -1 : (left.id > right.id ? 1 : 0);
    if (field == "style") {
        return left.style < right.style ? -1 : (left.style > right.style ? 1 : 0);
    }
    if (field == "color") {
        return left.color < right.color ? -1 : (left.color > right.color ? 1 : 0);
    }
    if (field == "band") {
        return left.band < right.band ? -1 : (left.band > right.band ? 1 : 0);
    }
    i64 a = 0;
    i64 b = 0;
    if (field == "bpm") { a = left.bpm; b = right.bpm; }
    else if (field == "duration") { a = left.duration; b = right.duration; }
    else if (field == "zoom") { a = left.zoom; b = right.zoom; }
    else if (field == "score") { a = left.score; b = right.score; }
    else if (field == "peak") { a = left.peak; b = right.peak; }
    else if (field == "energy") { a = left.energy; b = right.energy; }
    else if (field == "complexity") { a = left.complexity; b = right.complexity; }
    else if (field == "low") { a = left.low; b = right.low; }
    else if (field == "mid") { a = left.mid; b = right.mid; }
    else { a = left.high; b = right.high; }
    return a < b ? -1 : (a > b ? 1 : 0);
}

vector<View> srch_select(const Registry &repository, const Query &query) {
    vector<View> rows;
    for (const Track &track : repository.all_tracks()) {
        View view = met_view(track);
        if (srch_matches(view, query)) rows.push_back(view);
    }
    sort(rows.begin(), rows.end(), [&](const View &left, const View &right) {
        int primary = compare_primary(left, right, query.sort);
        if (primary != 0) {
            return query.order == "desc" ? primary > 0 : primary < 0;
        }
        return left.id < right.id;
    });
    if (query.limit > 0 && static_cast<i64>(rows.size()) > query.limit) {
        rows.resize(static_cast<size_t>(query.limit));
    }
    return rows;
}

}
