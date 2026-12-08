#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

namespace {

string optional_enum(const Args &args, const string &key,
                     initializer_list<const char *> choices) {
    if (!args.count(key)) return "";
    try {
        return lex_enum(args.at(key), choices);
    } catch (const LexFailure &) {
        throw LexFailure{Status::BadArg};
    }
}

i64 optional_int(const Args &args, const string &key, i64 low, i64 high) {
    if (!args.count(key)) return -1;
    try {
        return lex_int(args.at(key), low, high);
    } catch (const LexFailure &) {
        throw LexFailure{Status::BadArg};
    }
}

Query parse_query(const Args &args) {
    const char *allowed[] = {"race", "class", "min_level", "max_level", "sort", "order", "top"};
    for (const auto &entry : args) {
        bool known = false;
        for (const char *key : allowed) known = known || entry.first == key;
        if (!known) throw LexFailure{Status::BadArg};
    }
    Query query;
    query.race = optional_enum(args, "race", {"HUMAN", "ELF", "DWARF", "ORC"});
    query.klass = optional_enum(args, "class", {"WARRIOR", "MAGE", "ROGUE", "CLERIC"});
    query.minLevel = optional_int(args, "min_level", 0, 99);
    query.maxLevel = optional_int(args, "max_level", 0, 99);
    string sort = optional_enum(args, "sort", {"SCORE", "NAME", "LEVEL", "XP", "POINTS"});
    string order = optional_enum(args, "order", {"ASC", "DESC"});
    query.sort = sort.empty() ? "SCORE" : sort;
    query.order = order.empty() ? "DESC" : order;
    query.top = optional_int(args, "top", 1, 1000);
    return query;
}

bool matches(const Character &character, const Query &query) {
    if (!query.race.empty() && character.race != query.race) return false;
    if (!query.klass.empty() && character.klass != query.klass) return false;
    if (query.minLevel >= 0 && character.level < query.minLevel) return false;
    if (query.maxLevel >= 0 && character.level > query.maxLevel) return false;
    return true;
}

} // namespace

vector<string> srch_render_report(const vector<Character> &characters, const Args &args) {
    Query query = parse_query(args);
    vector<Character> rows;
    for (const Character &character : characters) {
        if (matches(character, query)) rows.push_back(character);
    }
    bool descending = query.order == "DESC";
    sort(rows.begin(), rows.end(), [&query, descending](const Character &left,
                                                       const Character &right) {
        int compared = 0;
        if (query.sort == "NAME") {
            if (left.name < right.name) compared = -1;
            else if (left.name > right.name) compared = 1;
        } else {
            i64 a = query.sort == "LEVEL" ? left.level
                   : query.sort == "XP" ? left.xp
                   : query.sort == "POINTS" ? left.points : left.score();
            i64 b = query.sort == "LEVEL" ? right.level
                   : query.sort == "XP" ? right.xp
                   : query.sort == "POINTS" ? right.points : right.score();
            if (a < b) compared = -1;
            else if (a > b) compared = 1;
        }
        if (compared != 0) return descending ? compared > 0 : compared < 0;
        return left.id < right.id;
    });
    if (query.top >= 0 && static_cast<i64>(rows.size()) > query.top) {
        rows.resize(static_cast<size_t>(query.top));
    }
    vector<i64> scores;
    for (const Character &row : rows) scores.push_back(row.score());
    vector<string> lines;
    lines.push_back("OK REPORT count=" + to_string(rows.size()) + " " +
                    met_summary(scores));
    for (size_t index = 0; index < rows.size(); ++index) {
        lines.push_back(met_rank(static_cast<i64>(index + 1), rows[index]));
    }
    return lines;
}

} // namespace engine
