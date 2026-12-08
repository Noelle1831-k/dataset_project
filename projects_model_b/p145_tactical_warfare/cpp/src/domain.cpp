#include "common.hpp"
#include <sstream>

using namespace std;
using namespace engine;

bool Unit::active() const {
    return status == "active";
}

string Unit::render() const {
    ostringstream line;
    line << "UNIT id=" << id << " side=" << side << " kind=" << kind
         << " x=" << x << " y=" << y << " hp=" << hp << " atk=" << atk
         << " range=" << range << " status=" << status;
    return line.str();
}

bool engine::dom_valid_side(const string &side) {
    return side == "blue" || side == "red";
}

bool engine::dom_valid_kind(const string &kind) {
    return kind == "infantry" || kind == "cavalry" || kind == "artillery";
}

bool engine::dom_valid_status(const string &status) {
    return status == "active" || status == "dead";
}

int engine::dom_move_limit(const string &kind) {
    if (kind == "cavalry") {
        return 4;
    }
    if (kind == "infantry") {
        return 2;
    }
    if (kind == "artillery") {
        return 1;
    }
    return 0;
}

int engine::dom_manhattan(int ax, int ay, int bx, int by) {
    return abs(ax - bx) + abs(ay - by);
}

int engine::dom_damage(const Unit &attacker, int distance) {
    int raw = attacker.atk - distance;
    return raw > 1 ? raw : 1;
}

Status engine::dom_build_unit(const Parsed &parsed, Unit &out) {
    const vector<string> required{"id", "side", "kind", "x", "y", "hp", "atk", "range"};
    if (!parsed.only(required)) {
        return Status::Syntax;
    }
    for (const string &key : required) {
        if (!parsed.has(key)) {
            return Status::Syntax;
        }
    }
    string id = parsed.get("id");
    if (id.empty() || id.size() > 20) {
        return Status::BadArg;
    }
    for (char ch : id) {
        bool valid = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                     (ch >= '0' && ch <= '9') || ch == '_';
        if (!valid) {
            return Status::BadArg;
        }
    }
    out.id = id;
    out.side = parsed.get("side");
    out.kind = parsed.get("kind");
    if (!dom_valid_side(out.side) || !dom_valid_kind(out.kind)) {
        return Status::BadArg;
    }
    int values[5] = {0, 0, 0, 0, 0};
    if (parsed.integer("x", values[0], true, 0, -100000, 100000) != Status::Ok ||
        parsed.integer("y", values[1], true, 0, -100000, 100000) != Status::Ok ||
        parsed.integer("hp", values[2], true, 0, 1, kMaxHp) != Status::Ok ||
        parsed.integer("atk", values[3], true, 0, 1, kMaxAtk) != Status::Ok ||
        parsed.integer("range", values[4], true, 0, 1, kMaxRange) != Status::Ok) {
        return Status::BadArg;
    }
    out.x = values[0];
    out.y = values[1];
    out.hp = values[2];
    out.atk = values[3];
    out.range = values[4];
    out.status = "active";
    return Status::Ok;
}
