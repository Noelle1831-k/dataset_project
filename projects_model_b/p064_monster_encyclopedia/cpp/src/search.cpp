#include "common.hpp"
using namespace std;
using namespace engine;

static i64 tierRank(const string &tier) {
    return tier == "boss" ? 2 : tier == "elite" ? 1 : 0;
}

static i64 scalar(const Monster &monster, const string &key) {
    if (key == "id") return monster.id;
    if (key == "hp") return monster.hp;
    if (key == "atk") return monster.atk;
    if (key == "def") return monster.defense;
    if (key == "reward") return monster.reward;
    if (key == "tier") return tierRank(tierOf(monster.reward));
    return monster.defeated;
}

static bool matches(const Monster &monster, const string &field, const string &value) {
    if (field == "element") return monster.element == value;
    if (field == "tier") return tierOf(monster.reward) == value;
    if (field == "defeated") return monster.defeated == decodeInt(value);
    return monster.name == value;
}

vector<string> engine::filterRecords(const Registry &reg, const Parsed &parsed) {
    static const vector<string> allowed = {"field", "value", "sort", "order", "topk"};
    for (const auto &pair : parsed.pairs) {
        if (find(allowed.begin(), allowed.end(), pair.key) == allowed.end()) throw BadArg{};
    }
    bool hasField = parsed.has("field");
    bool hasValue = parsed.has("value");
    if (hasField != hasValue) throw BadArg{};
    const string field = hasField ? parsed.get("field") : "";
    const string value = hasValue ? parsed.get("value") : "";
    if (hasField && field != "element" && field != "tier" &&
        field != "defeated" && field != "name") throw BadArg{};
    if (field == "element") {
        static const vector<string> elements = {"fire", "water", "earth", "air", "dark", "light"};
        if (find(elements.begin(), elements.end(), value) == elements.end()) throw BadArg{};
    }
    if (field == "tier" && value != "normal" && value != "elite" && value != "boss") throw BadArg{};
    if (field == "defeated") decodeInt(value);
    const string sort = parsed.has("sort") ? parsed.get("sort") : "id";
    static const vector<string> sorts = {"id", "name", "hp", "atk", "def", "reward", "tier", "defeated"};
    if (find(sorts.begin(), sorts.end(), sort) == sorts.end()) throw BadArg{};
    const string order = parsed.has("order") ? parsed.get("order") : "asc";
    if (order != "asc" && order != "desc") throw BadArg{};
    i64 topk = decodeInt(parsed.has("topk") ? parsed.get("topk") : "20");
    if (topk < 1) throw BadArg{};
    vector<const Monster *> rows;
    for (const auto &monster : reg.items) {
        if (!hasField || matches(monster, field, value)) rows.push_back(&monster);
    }
    stable_sort(rows.begin(), rows.end(), [](const Monster *a, const Monster *b) {
        return a->id < b->id;
    });
    if (sort == "name") {
        stable_sort(rows.begin(), rows.end(), [&](const Monster *a, const Monster *b) {
            return order == "desc" ? a->name > b->name : a->name < b->name;
        });
    } else {
        stable_sort(rows.begin(), rows.end(), [&](const Monster *a, const Monster *b) {
            i64 left = scalar(*a, sort), right = scalar(*b, sort);
            return order == "desc" ? left > right : left < right;
        });
    }
    vector<string> lines;
    i64 shown = 0;
    for (const Monster *monster : rows) {
        if (shown++ >= topk) break;
        lines.push_back(monsterLine(*monster));
    }
    lines.push_back("COUNT shown=" + to_string(shown > topk ? topk : shown) +
                    " total=" + to_string(static_cast<i64>(rows.size())));
    return lines;
}
