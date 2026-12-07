#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine() = default;

void OperationEngine::require_state() const {
    if (!registry_.ready) {
        throw ParseFailure(Status::State);
    }
}

string OperationEngine::op_init(const Fields &fields) {
    if (!fields.only({"tower", "dice", "sides", "seed"})) {
        throw ParseFailure(Status::BadArg);
    }
    string tower = lex_decode_name(*fields.get("tower"));
    i64 dice = lex_decode_int(*fields.get("dice"), 1, MAX_DICE);
    i64 sides = lex_decode_int(*fields.get("sides"), 2, MAX_SIDES);
    i64 seed = lex_decode_int(*fields.get("seed"), 0, MAX_SEED);
    registry_.reset(dom_make_config(tower, dice, sides, seed));
    journal_.clear();
    sequence_ = 0;
    next_roll_ = 1;
    return "OK INIT tower=" + tower + " dice=" + to_string(dice)
        + " sides=" + to_string(sides) + " seed=" + to_string(seed);
}

string OperationEngine::op_roll(const Fields &fields) {
    if (!fields.only({"player"})) {
        throw ParseFailure(Status::BadArg);
    }
    string player = lex_decode_name(*fields.get("player"));
    require_state();
    journal_.record(registry_, sequence_, next_roll_);
    sequence_ += 1;
    i64 player_id = registry_.player_id(player);
    Roll roll = dom_build_roll(registry_.config, next_roll_, player, player_id, sequence_);
    registry_.add(roll);
    next_roll_ += 1;
    return "ROLL id=" + to_string(roll.roll_id) + " player=" + player
        + " dice=" + dom_csv(roll) + " total=" + to_string(roll.total)
        + " best=" + to_string(roll.best);
}

string OperationEngine::op_inspect(const Fields &fields) {
    if (!fields.only({"id"})) {
        throw ParseFailure(Status::BadArg);
    }
    i64 roll_id = lex_decode_int(*fields.get("id"), 1, 1000000);
    require_state();
    const Roll *roll = registry_.get(roll_id);
    if (roll == nullptr) {
        throw ParseFailure(Status::NotFound);
    }
    return "INSPECT id=" + to_string(roll->roll_id) + " player=" + roll->player
        + " dice=" + dom_csv(*roll) + " total=" + to_string(roll->total)
        + " best=" + to_string(roll->best);
}

string OperationEngine::op_filter(const Fields &fields) {
    if (!fields.subset({"player", "min_total", "max_total", "face"})) {
        throw ParseFailure(Status::BadArg);
    }
    require_state();
    string player_value;
    const string *player = nullptr;
    if (fields.get("player") != nullptr) {
        player_value = lex_decode_name(*fields.get("player"));
        player = &player_value;
    }
    string min_text = fields.get("min_total") == nullptr ? "0" : *fields.get("min_total");
    string max_text = fields.get("max_total") == nullptr ? "1000000" : *fields.get("max_total");
    i64 minimum = lex_decode_int(min_text, 0, 1000000);
    i64 maximum = lex_decode_int(max_text, 0, 1000000);
    if (minimum > maximum) {
        throw ParseFailure(Status::Range);
    }
    i64 face_value = 0;
    const i64 *face = nullptr;
    if (fields.get("face") != nullptr) {
        face_value = lex_decode_int(*fields.get("face"), 1, registry_.config.sides);
        if (!dom_valid_face(face_value, registry_.config.sides)) {
            throw ParseFailure(Status::Range);
        }
        face = &face_value;
    }
    vector<Roll> chosen = srch_filter(registry_.all_rolls(), player, minimum, maximum, face);
    string ids;
    for (size_t index = 0; index < chosen.size(); ++index) {
        if (index > 0) {
            ids += ",";
        }
        ids += to_string(chosen[index].roll_id);
    }
    if (ids.empty()) {
        ids = "-";
    }
    return "FILTER count=" + to_string(chosen.size()) + " ids=" + ids;
}

string OperationEngine::op_leaderboard(const Fields &fields) {
    if (!fields.only({"top"})) {
        throw ParseFailure(Status::BadArg);
    }
    i64 top = lex_decode_int(*fields.get("top"), 1, 10);
    require_state();
    vector<Roll> ranked = srch_rank(registry_.all_rolls(), top);
    if (ranked.empty()) {
        return "LEADERBOARD empty";
    }
    string text;
    for (size_t index = 0; index < ranked.size(); ++index) {
        if (index > 0) {
            text += "\n";
        }
        const Roll &roll = ranked[index];
        text += "RANK " + to_string(index + 1) + " id=" + to_string(roll.roll_id)
            + " player=" + roll.player + " total=" + to_string(roll.total)
            + " best=" + to_string(roll.best);
    }
    return text;
}

string OperationEngine::op_undo(const Fields &fields) {
    if (!fields.only({"n"})) {
        throw ParseFailure(Status::BadArg);
    }
    i64 count = lex_decode_int(*fields.get("n"), 1, 4);
    require_state();
    i64 active = static_cast<i64>(registry_.active_count());
    if (active == 0) {
        throw ParseFailure(Status::Empty);
    }
    if (count > active) {
        throw ParseFailure(Status::Range);
    }
    Replay replay = journal_.rollback(count, registry_);
    sequence_ = replay.sequence;
    next_roll_ = replay.next_roll;
    return "UNDO removed=" + to_string(replay.removed)
        + " active=" + to_string(registry_.active_count());
}

string OperationEngine::op_stats(const Fields &fields) {
    if (fields.size() > 0) {
        throw ParseFailure(Status::BadArg);
    }
    require_state();
    return met_stats_line(met_compute(registry_.all_rolls()));
}
