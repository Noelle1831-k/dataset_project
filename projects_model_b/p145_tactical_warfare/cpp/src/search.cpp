#include "common.hpp"
#include <sstream>

using namespace std;
using namespace engine;

static bool text_less(const string &left, const string &right) {
    return left < right;
}

Status engine::srch_units_report(Registry &registry, const Parsed &parsed,
                                 vector<string> &lines) {
    if (!parsed.only({"mode", "side", "status", "kind", "minhp", "maxhp",
                      "sort", "limit"})) {
        return Status::Syntax;
    }
    string side = parsed.get("side", "all");
    string status = parsed.get("status", "all");
    string kind = parsed.get("kind", "all");
    if ((side != "all" && !dom_valid_side(side)) ||
        (status != "all" && !dom_valid_status(status)) ||
        (kind != "all" && !dom_valid_kind(kind))) {
        return Status::BadArg;
    }
    int minhp = 0;
    int maxhp = 999;
    int limit = 100;
    if (parsed.integer("minhp", minhp, false, 0, 0, 999) != Status::Ok ||
        parsed.integer("maxhp", maxhp, false, 999, 0, 999) != Status::Ok) {
        return Status::BadArg;
    }
    if (minhp > maxhp) {
        return Status::BadArg;
    }
    string sort_mode = parsed.get("sort", "id_asc");
    if (sort_mode != "id_asc" && sort_mode != "hp_desc" && sort_mode != "hp_asc" &&
        sort_mode != "atk_desc") {
        return Status::BadArg;
    }
    if (parsed.integer("limit", limit, false, 100, 1, 100) != Status::Ok) {
        return Status::BadArg;
    }
    vector<Unit> units;
    for (const auto &entry : registry.units) {
        const Unit &unit = entry.second;
        if ((side == "all" || unit.side == side) &&
            (status == "all" || unit.status == status) &&
            (kind == "all" || unit.kind == kind) &&
            unit.hp >= minhp && unit.hp <= maxhp) {
            units.push_back(unit);
        }
    }
    sort(units.begin(), units.end(), [&sort_mode](const Unit &left, const Unit &right) {
        if (sort_mode == "hp_desc" && left.hp != right.hp) {
            return left.hp > right.hp;
        }
        if (sort_mode == "hp_asc" && left.hp != right.hp) {
            return left.hp < right.hp;
        }
        if (sort_mode == "atk_desc" && left.atk != right.atk) {
            return left.atk > right.atk;
        }
        return text_less(left.id, right.id);
    });
    if (units.empty()) {
        lines.push_back("EMPTY units");
        return Status::Ok;
    }
    for (int index = 0; index < static_cast<int>(units.size()) && index < limit;
         ++index) {
        lines.push_back(units[static_cast<size_t>(index)].render());
    }
    return Status::Ok;
}

Status engine::srch_leaderboard(Registry &registry, const Parsed &parsed,
                                vector<string> &lines) {
    if (!parsed.only({"mode", "limit"})) {
        return Status::Syntax;
    }
    int limit = 2;
    if (parsed.integer("limit", limit, false, 2, 1, 2) != Status::Ok) {
        return Status::BadArg;
    }
    vector<LeaderRow> rows{registry.score_line("blue"), registry.score_line("red")};
    sort(rows.begin(), rows.end(), [](const LeaderRow &left, const LeaderRow &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return text_less(left.side, right.side);
    });
    for (int index = 0; index < static_cast<int>(rows.size()) && index < limit;
         ++index) {
        const LeaderRow &row = rows[static_cast<size_t>(index)];
        ostringstream out;
        out << "SIDE side=" << row.side << " score=" << row.score
            << " kills=" << row.kills << " damage=" << row.damage
            << " active=" << row.active;
        lines.push_back(out.str());
    }
    return Status::Ok;
}
