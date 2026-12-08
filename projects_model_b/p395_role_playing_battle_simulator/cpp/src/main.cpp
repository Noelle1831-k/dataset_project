#include "common.hpp"
using namespace std;
using namespace engine;

struct Result {
    vector<string> lines;
    bool stop = false;
};

static Result dispatch(Engine &engine, const string &command, const map<string, string> &fields) {
    if (command == "EXIT" || command == "QUIT") {
        if (!fields.empty()) throw InputError("ARG");
        return Result{{"OK BYE"}, true};
    }
    if (command == "INIT") {
        optional_fields(fields, {"teama", "teamb"});
        string first = fields.count("teama") ? fields.at("teama") : "BLUE";
        string second = fields.count("teamb") ? fields.at("teamb") : "RED";
        if (!valid_identifier(first) || !valid_identifier(second)) throw InputError("ARG");
        return Result{{engine.init(first, second)}, false};
    }
    if (command == "REGISTER") {
        vector<string> values = require_all(fields, {"id", "side", "role", "hp", "atk", "def", "spd"});
        string side = values[1];
        string role = values[2];
        transform(side.begin(), side.end(), side.begin(), [](unsigned char c) { return static_cast<char>(toupper(c)); });
        transform(role.begin(), role.end(), role.begin(), [](unsigned char c) { return static_cast<char>(tolower(c)); });
        if (!valid_identifier(values[0])) throw InputError("ARG");
        if ((side != "A" && side != "B") || !known_role(role)) throw InputError("ARG");
        i64 hp = decode_int(values[3], 1, 9999);
        i64 atk = decode_int(values[4], 1, 999);
        i64 defense = decode_int(values[5], 0, 999);
        i64 spd = decode_int(values[6], 1, 999);
        return Result{{engine.reg(values[0], side, role, hp, atk, defense, spd)}, false};
    }
    if (command == "ACT") {
        vector<string> values = require_all(fields, {"actor", "target", "skill"});
        string skill = values[2];
        transform(skill.begin(), skill.end(), skill.begin(), [](unsigned char c) { return static_cast<char>(tolower(c)); });
        if (!valid_identifier(values[0]) || !valid_identifier(values[1]) || !known_skill(skill)) throw InputError("ARG");
        return Result{{engine.act(values[0], values[1], skill)}, false};
    }
    if (command == "UNDO") {
        if (!fields.empty()) throw InputError("ARG");
        return Result{{engine.undo()}, false};
    }
    if (command == "STATE") {
        if (!fields.empty()) throw InputError("ARG");
        vector<string> lines = {engine.status_line()};
        vector<string> units = engine.unit_lines();
        lines.insert(lines.end(), units.begin(), units.end());
        return Result{lines, false};
    }
    if (command == "REPORT") {
        optional_fields(fields, {"side", "role", "sort", "top"});
        string side = fields.count("side") ? fields.at("side") : "";
        string role = fields.count("role") ? fields.at("role") : "";
        string field = fields.count("sort") ? fields.at("sort") : "hp";
        i64 top = decode_int(fields.count("top") ? fields.at("top") : "20", 1, 20);
        transform(side.begin(), side.end(), side.begin(), [](unsigned char c) { return static_cast<char>(toupper(c)); });
        transform(role.begin(), role.end(), role.begin(), [](unsigned char c) { return static_cast<char>(tolower(c)); });
        transform(field.begin(), field.end(), field.begin(), [](unsigned char c) { return static_cast<char>(tolower(c)); });
        if (!side.empty() && side != "A" && side != "B") throw InputError("ARG");
        if (!role.empty() && !known_role(role)) throw InputError("ARG");
        if (field != "hp" && field != "atk" && field != "def" && field != "spd" && field != "energy") throw InputError("ARG");
        vector<Unit> selected = filter_units(engine.registry.all(), side, role);
        return Result{render_report(selected, field, top), false};
    }
    throw InputError("UNKNOWN");
}

int main() {
    ios::sync_with_stdio(false);
    Engine engine;
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens = tokenize(raw);
        if (tokens.empty()) continue;
        try {
            Lexed line = decode_fields(tokens);
            Result result = dispatch(engine, line.command, line.fields);
            for (const string &output : result.lines) cout << output << '\n';
            if (result.stop) break;
        } catch (const InputError &error) {
            cout << "ERR " << error.code << '\n';
        } catch (...) {
            cout << "ERR UNKNOWN\n";
        }
    }
    return 0;
}
