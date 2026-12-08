#include "common.hpp"

using namespace std;

namespace engine {
void OperationEngine::capture() { journal_.capture(registry_.all(), has_pref_, pref_); }

Game OperationEngine::register_game(const map<string, string>& args) {
    Game game = build_game(args);
    if (registry_.contains(game.id)) throw ProtocolError{"EXISTS", game.id};
    capture();
    registry_.add(game);
    return game;
}

UpdateOutcome OperationEngine::update(const map<string, string>& args) {
    vector<string> allowed = PATCH_KEYS;
    allowed.push_back("id");
    ensure_allowed(args, allowed);
    ensure_required(args, vector<string>{"id"});
    bool any_patch = false;
    for (const string& key : PATCH_KEYS) {
        if (args.count(key) != 0) any_patch = true;
    }
    if (!any_patch) throw ProtocolError{"MISSING", "field"};
    Game old = registry_.get(args.at("id"));
    Game fresh = apply_patch(old, args);
    int changed = 0;
    for (const string& key : PATCH_KEYS) {
        if (args.count(key) != 0) ++changed;
    }
    capture();
    registry_.replace(fresh);
    return UpdateOutcome{fresh, changed};
}

Game OperationEngine::remove(const map<string, string>& args) {
    ensure_allowed(args, vector<string>{"id"});
    ensure_required(args, vector<string>{"id"});
    Game old = registry_.get(args.at("id"));
    capture();
    registry_.remove(old.id);
    return old;
}

Preferences OperationEngine::set_preferences(const map<string, string>& args) {
    Preferences fresh = build_preferences(args);
    capture();
    pref_ = fresh;
    has_pref_ = true;
    return fresh;
}

int OperationEngine::recommend_top(const map<string, string>& args) const {
    ensure_allowed(args, vector<string>{"top"});
    if (!has_pref_) throw ProtocolError{"NO_PROFILE", ""};
    i64 top = decode_int(args, "top", false, pref_.top);
    if (top < 1 || top > 50) throw ProtocolError{"BAD_ARG", "top"};
    return static_cast<int>(top);
}

RollbackOutcome OperationEngine::rollback(const map<string, string>& args) {
    ensure_allowed(args, vector<string>{"steps"});
    ensure_required(args, vector<string>{"steps"});
    i64 steps = decode_int(args, "steps");
    RollbackResult result = journal_.rollback(steps, registry_);
    has_pref_ = result.has_pref;
    pref_ = result.pref;
    return RollbackOutcome{steps, result.remaining, result.has_pref, result.pref};
}

GameRegistry& OperationEngine::registry() { return registry_; }
const GameRegistry& OperationEngine::registry() const { return registry_; }
bool OperationEngine::has_pref() const { return has_pref_; }
const Preferences& OperationEngine::pref() const { return pref_; }
}
