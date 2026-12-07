#include "common.hpp"

using namespace std;
using namespace engine;

Engine::Engine() : state_(), registry_(state_.players), journal_() {}

void Engine::reset_registry() {
    registry_ = Registry(state_.players);
}

Status Engine::init_guard() const {
    return state_.initialized ? Status::Ok : Status::NoInit;
}

Status Engine::integer_field(const Command &command, const string &key,
                             i64 &value) const {
    return parse_integer(command.get(key), value) ? Status::Ok : Status::BadArg;
}

Status Engine::init(const Command &command, vector<string> &lines) {
    if (!command.only({"budget", "wage_cap"}) ||
        !command.require({"budget", "wage_cap"})) {
        return Status::BadArg;
    }
    i64 budget = 0;
    i64 cap = 0;
    if (integer_field(command, "budget", budget) != Status::Ok ||
        integer_field(command, "wage_cap", cap) != Status::Ok) {
        return Status::BadArg;
    }
    if (!in_range(budget, 0, 1000000) || !in_range(cap, 1, 100000)) {
        return Status::BadArg;
    }
    state_ = GameState();
    state_.initialized = true;
    state_.budget = budget;
    state_.wageCap = cap;
    reset_registry();
    journal_.clear();
    lines.push_back("OK INIT budget=" + to_string(budget) +
                    " wage_cap=" + to_string(cap));
    return Status::Ok;
}

Status Engine::sign(const Command &command, vector<string> &lines) {
    const Status guard = init_guard();
    if (guard != Status::Ok) {
        return guard;
    }
    if (!command.only({"id", "role", "rating", "wage", "form"}) ||
        !command.require({"id", "role", "rating", "wage"})) {
        return Status::BadArg;
    }
    const string id = command.get("id");
    if (!valid_identity(id)) {
        return Status::BadArg;
    }
    string role;
    if (!choose(command.get("role"), {"GK", "DEF", "MID", "FWD"}, role)) {
        return Status::BadArg;
    }
    i64 rating = 0;
    i64 wage = 0;
    i64 form = 0;
    if (integer_field(command, "rating", rating) != Status::Ok ||
        integer_field(command, "wage", wage) != Status::Ok ||
        integer_field(command, "form", form) != Status::Ok) {
        if (!parse_integer(command.get("form", "50"), form)) {
            return Status::BadArg;
        }
    }
    if (!in_range(rating, 0, 100) || !in_range(wage, 1, 10000) ||
        !in_range(form, 0, 100)) {
        return Status::BadArg;
    }
    if (registry_.has(id)) {
        return Status::Duplicate;
    }
    if (registry_.total_wage() + wage > state_.wageCap) {
        return Status::WageCap;
    }
    const i64 fee = wage * 2 + rating * 10;
    if (fee > state_.budget) {
        return Status::Budget;
    }
    journal_.record("SIGN", state_);
    state_.budget -= fee;
    registry_.add(make_player(id, role, rating, wage, form));
    lines.push_back("OK SIGN id=" + id + " role=" + role + " rating=" +
                    to_string(rating) + " form=" + to_string(form) + " wage=" +
                    to_string(wage) + " fee=" + to_string(fee) + " budget=" +
                    to_string(state_.budget));
    return Status::Ok;
}

Status Engine::train(const Command &command, vector<string> &lines) {
    const Status guard = init_guard();
    if (guard != Status::Ok) {
        return guard;
    }
    if (!command.only({"id", "points"}) ||
        !command.require({"id", "points"})) {
        return Status::BadArg;
    }
    Player *player = registry_.get(command.get("id"));
    if (player == nullptr) {
        return Status::NotFound;
    }
    i64 points = 0;
    if (integer_field(command, "points", points) != Status::Ok ||
        !in_range(points, 1, 10)) {
        return Status::BadArg;
    }
    const i64 cost = points * 75;
    if (cost > state_.budget) {
        return Status::Budget;
    }
    journal_.record("TRAIN", state_);
    state_.budget -= cost;
    player->rating = min<i64>(100, player->rating + points);
    player->form = min<i64>(100, player->form + points * 2);
    player->trainings += 1;
    lines.push_back("OK TRAIN id=" + player->id + " points=" +
                    to_string(points) + " rating=" + to_string(player->rating) +
                    " form=" + to_string(player->form) + " cost=" +
                    to_string(cost) + " budget=" + to_string(state_.budget));
    return Status::Ok;
}

Status Engine::match(const Command &command, vector<string> &lines) {
    const Status guard = init_guard();
    if (guard != Status::Ok) {
        return guard;
    }
    if (!command.only({"opponent", "tactic"}) ||
        !command.require({"opponent", "tactic"})) {
        return Status::BadArg;
    }
    i64 opponent = 0;
    if (integer_field(command, "opponent", opponent) != Status::Ok ||
        !in_range(opponent, 0, 100)) {
        return Status::BadArg;
    }
    string tactic;
    if (!choose(command.get("tactic"), {"ATTACK", "BALANCED", "DEFEND"},
                tactic)) {
        return Status::BadArg;
    }
    if (registry_.size() < 3) {
        return Status::Empty;
    }
    i64 totalRating = 0;
    i64 totalForm = 0;
    for (const Player &player : registry_.all()) {
        totalRating += player.rating;
        totalForm += player.form;
    }
    const i64 count = static_cast<i64>(registry_.size());
    const i64 power = (2 * totalRating + totalForm) / (3 * count);
    i64 adjustment = 0;
    if (tactic == "ATTACK") {
        adjustment = 6;
    } else if (tactic == "DEFEND") {
        adjustment = -5;
    }
    const i64 effective = max<i64>(0, power + adjustment);
    const i64 margin = effective - opponent;
    const MatchOutcome outcome = match_outcome(margin);
    journal_.record("MATCH", state_);
    state_.tick += 1;
    state_.budget += outcome.reward;
    state_.points += outcome.points;
    if (outcome.result == "WIN") {
        state_.wins += 1;
    } else if (outcome.result == "DRAW") {
        state_.draws += 1;
    } else {
        state_.losses += 1;
    }
    lines.push_back("OK MATCH tick=" + to_string(state_.tick) + " result=" +
                    outcome.result + " power=" + to_string(power) +
                    " effective=" + to_string(effective) + " margin=" +
                    to_string(margin) + " tactic=" + tactic + " reward=" +
                    to_string(outcome.reward) + " points=" +
                    to_string(state_.points) + " budget=" +
                    to_string(state_.budget));
    return Status::Ok;
}

Status Engine::rollback(const Command &command, vector<string> &lines) {
    const Status guard = init_guard();
    if (guard != Status::Ok) {
        return guard;
    }
    if (!command.only({"steps"}) || !command.require({"steps"})) {
        return Status::BadArg;
    }
    i64 steps = 0;
    if (integer_field(command, "steps", steps) != Status::Ok ||
        !in_range(steps, 1, 1000)) {
        return Status::BadArg;
    }
    GameState restored;
    if (journal_.rewind(steps, restored) != Status::Ok) {
        return Status::NoHistory;
    }
    state_ = restored;
    reset_registry();
    lines.push_back("OK ROLLBACK steps=" + to_string(steps) + " tick=" +
                    to_string(state_.tick) + " budget=" +
                    to_string(state_.budget) + " players=" +
                    to_string(registry_.size()) + " points=" +
                    to_string(state_.points));
    return Status::Ok;
}

const GameState &Engine::state() const {
    return state_;
}

Journal &Engine::journal() {
    return journal_;
}
