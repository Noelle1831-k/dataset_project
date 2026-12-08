#include "common.hpp"
using namespace std;
using namespace engine;

static string option(const map<string, string> &opts, const string &key, const string &fallback) {
    auto found = opts.find(key);
    return found == opts.end() ? fallback : found->second;
}

static int compare_text(const string &left, const string &right) {
    if (left < right) return -1;
    if (left > right) return 1;
    return 0;
}

vector<string> engine::apply_filter(const Registry &registry, const vector<string> &tokens) {
    set<string> allowed = {"class", "id", "status", "minattack", "maxattack", "minshield",
                           "maxshield", "minhull", "maxhull", "sort", "desc", "limit"};
    map<string, string> opts = parse_kv(tokens, allowed);
    string cls = option(opts, "class", "any");
    for (char &ch : cls) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    if (cls != "any" && cls != "scout" && cls != "frigate" && cls != "cruiser" && cls != "dread") throw EngineError("ARG");
    string status = option(opts, "status", "any");
    for (char &ch : status) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    if (status != "any" && status != "ready" && status != "deployed" && status != "destroyed") throw EngineError("ARG");
    string id_filter = option(opts, "id", "");
    if (!id_filter.empty()) id_filter = parse_identifier(id_filter);
    i64 min_attack = parse_int(option(opts, "minattack", "0"), 0, 300);
    i64 max_attack = parse_int(option(opts, "maxattack", "300"), 0, 300);
    i64 min_shield = parse_int(option(opts, "minshield", "0"), 0, 300);
    i64 max_shield = parse_int(option(opts, "maxshield", "300"), 0, 300);
    i64 min_hull = parse_int(option(opts, "minhull", "0"), 0, 9999);
    i64 max_hull = parse_int(option(opts, "maxhull", "9999"), 0, 9999);
    if (min_attack > max_attack || min_shield > max_shield || min_hull > max_hull) throw EngineError("RANGE");
    string sort_field = option(opts, "sort", "id");
    for (char &ch : sort_field) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    if (sort_field != "attack" && sort_field != "shield" && sort_field != "speed" &&
        sort_field != "hull" && sort_field != "id" && sort_field != "class" && sort_field != "status") throw EngineError("ARG");
    i64 desc = parse_int(option(opts, "desc", "0"), 0, 1);
    i64 limit = parse_int(option(opts, "limit", "64"), 1, 64);
    vector<Ship> picked;
    for (const Ship &ship : registry.all_ships()) {
        if (cls != "any" && ship.cls != cls) continue;
        if (status != "any" && status_name(ship.status) != status) continue;
        if (!id_filter.empty() && ship.ident != id_filter) continue;
        if (ship.attack < min_attack || ship.attack > max_attack) continue;
        if (ship.shield < min_shield || ship.shield > max_shield) continue;
        if (ship.hull < min_hull || ship.hull > max_hull) continue;
        picked.push_back(ship);
    }
    auto comparator = [&](const Ship &a, const Ship &b) {
        int result = 0;
        if (sort_field == "attack") result = a.attack < b.attack ? -1 : (a.attack > b.attack ? 1 : 0);
        else if (sort_field == "shield") result = a.shield < b.shield ? -1 : (a.shield > b.shield ? 1 : 0);
        else if (sort_field == "speed") result = a.speed < b.speed ? -1 : (a.speed > b.speed ? 1 : 0);
        else if (sort_field == "hull") result = a.hull < b.hull ? -1 : (a.hull > b.hull ? 1 : 0);
        else if (sort_field == "class") result = compare_text(a.cls, b.cls);
        else if (sort_field == "status") result = compare_text(status_name(a.status), status_name(b.status));
        else result = compare_text(a.ident, b.ident);
        if (result == 0) return a.ident < b.ident;
        return desc == 1 ? result > 0 : result < 0;
    };
    sort(picked.begin(), picked.end(), comparator);
    vector<string> lines;
    i64 visible = min<i64>(limit, static_cast<i64>(picked.size()));
    for (i64 i = 0; i < visible; ++i) {
        const Ship &s = picked[static_cast<size_t>(i)];
        lines.push_back("SHIP " + s.ident + " " + s.cls + " attack=" + to_string(s.attack) +
            " shield=" + to_string(s.shield) + " speed=" + to_string(s.speed) + " hull=" + to_string(s.hull) +
            " status=" + status_name(s.status) + " sector=" + to_string(s.sector));
    }
    lines.push_back("COUNT " + to_string(visible));
    return lines;
}
