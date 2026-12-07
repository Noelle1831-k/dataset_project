#include "common.hpp"
using namespace std;
using namespace engine;

static i64 fieldNumber(const string &field, const string &raw) {
    i64 value = decodeInt(raw);
    if (field == "hp" && (value < 1 || value > 9999)) throw BadArg{};
    if ((field == "atk" || field == "def" || field == "reward") && value > 999) throw BadArg{};
    return value;
}

vector<string> engine::opRegister(Registry &reg, const Parsed &parsed) {
    Monster monster = buildMonster(parsed);
    if (!reg.add(monster)) return {"ERR DUP id=" + to_string(monster.id)};
    return {"OK REGISTER id=" + to_string(monster.id) +
            " total=" + to_string(reg.size())};
}

vector<string> engine::opUpdate(Registry &reg, const Parsed &parsed) {
    exactShape(parsed, {"id", "field", "value"});
    i64 id = decodeInt(parsed.get("id"));
    if (id < 1 || id > 9999) throw BadArg{};
    Monster *monster = reg.find(id);
    if (monster == nullptr) return {"ERR NOT_FOUND id=" + to_string(id)};
    const string &field = parsed.get("field");
    const string &raw = parsed.get("value");
    if (field == "name") {
        if (raw.size() < 1 || raw.size() > 24 || raw.find('=') != string::npos) throw BadArg{};
        monster->name = raw;
    } else if (field == "element") {
        static const vector<string> elements = {"fire", "water", "earth", "air", "dark", "light"};
        if (find(elements.begin(), elements.end(), raw) == elements.end()) throw BadArg{};
        monster->element = raw;
    } else if (field == "hp") {
        monster->hp = fieldNumber(field, raw);
    } else if (field == "atk") {
        monster->atk = fieldNumber(field, raw);
    } else if (field == "def") {
        monster->defense = fieldNumber(field, raw);
    } else if (field == "reward") {
        monster->reward = fieldNumber(field, raw);
    } else {
        throw BadArg{};
    }
    string shown = (field == "name" || field == "element") ? raw : to_string(fieldNumber(field, raw));
    return {"OK UPDATE id=" + to_string(id) + " field=" + field + " value=" + shown};
}

vector<string> engine::opDefeat(Registry &reg, const Parsed &parsed) {
    exactShape(parsed, {"id"});
    i64 id = decodeInt(parsed.get("id"));
    if (id < 1 || id > 9999) throw BadArg{};
    Monster *monster = reg.find(id);
    if (monster == nullptr) return {"ERR NOT_FOUND id=" + to_string(id)};
    if (monster->defeated) return {"ERR DUP_DEFEAT id=" + to_string(id)};
    monster->defeated = 1;
    reg.earned += monster->reward;
    return {"OK DEFEAT id=" + to_string(id) + " reward=" + to_string(monster->reward) +
            " defeated=1"};
}
