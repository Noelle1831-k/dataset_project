#include "common.hpp"

using namespace std;
using namespace engine;

Status engine::ops_check_keys(const ArgMap &args,
                              initializer_list<const char *> allowed,
                              initializer_list<const char *> required,
                              string &error) {
    set<string> allowed_set;
    for (const char *key : allowed) {
        allowed_set.insert(key);
    }
    for (const auto &entry : args) {
        if (allowed_set.count(entry.first) == 0) {
            return fail(Status::BadArg, error, "ERR ARG");
        }
    }
    set<string> present;
    for (const auto &entry : args) {
        present.insert(entry.first);
    }
    for (const char *key : required) {
        if (present.count(key) == 0) {
            return fail(Status::BadArg, error, "ERR ARG");
        }
    }
    return Status::Ok;
}

Engine::Engine() {
    journal_.record(registry_, parties_, "init");
}

const Registry &Engine::registry() const {
    return registry_;
}

const PartyMap &Engine::parties() const {
    return parties_;
}

void Engine::commit(const string &label) {
    journal_.record(registry_, parties_, label);
}

Status Engine::register_hero(const ArgMap &args, vector<string> &output,
                             string &error) {
    if (!is_ok(ops_check_keys(args, {"id", "role", "power", "synergy"},
                               {"id", "role", "power", "synergy"}, error))) {
        return Status::BadArg;
    }
    string hero_id;
    if (!is_ok(lex_require_id(args.at("id"), hero_id, error))) {
        return Status::BadArg;
    }
    i64 power = 0;
    i64 synergy = 0;
    if (!is_ok(lex_decode_int(args.at("power"), 0, 10000, power, error)) ||
        !is_ok(lex_decode_int(args.at("synergy"), 0, 10000, synergy, error))) {
        return Status::Bounds;
    }
    Hero hero;
    if (!is_ok(dom_make_hero(hero_id, args.at("role"), power, synergy,
                             journal_.current_step() + 1, hero, error))) {
        return Status::BadRole;
    }
    if (!is_ok(reg_add(registry_, hero, error))) {
        return Status::Duplicate;
    }
    commit("register");
    output.push_back("OK REGISTER id=" + hero.id + " role=" + hero.role +
                     " power=" + to_string(hero.power) +
                     " synergy=" + to_string(hero.synergy));
    return Status::Ok;
}

Status Engine::form_party(const ArgMap &args, vector<string> &output,
                          string &error) {
    if (!is_ok(ops_check_keys(args, {"party", "members"}, {"party", "members"},
                              error))) {
        return Status::BadArg;
    }
    string party_id;
    if (!is_ok(lex_require_id(args.at("party"), party_id, error))) {
        return Status::BadArg;
    }
    if (parties_.count(party_id) != 0) {
        return fail(Status::Duplicate, error, "ERR DUPLICATE");
    }
    vector<string> members;
    if (!is_ok(lex_decode_list(args.at("members"), 3, 5, members, error))) {
        return Status::PartySize;
    }
    vector<Hero> heroes;
    for (const string &member : members) {
        const Hero *hero = reg_find(registry_, member);
        if (hero == nullptr) {
            return fail(Status::NotFound, error, "ERR NOT_FOUND");
    }
        heroes.push_back(*hero);
    }
    Party party;
    if (!is_ok(dom_make_party(party_id, members,
                              journal_.current_step() + 1, party, error))) {
        return Status::PartySize;
    }
    parties_[party_id] = party;
    commit("form");
    ScoreParts parts;
    met_score_components(heroes, parts);
    output.push_back("OK FORM party=" + party_id + " score=" +
                     to_string(parts.score) + " members=" +
                     to_string(members.size()));
    return Status::Ok;
}

Status Engine::update_hero(const ArgMap &args, vector<string> &output,
                           string &error) {
    if (!is_ok(ops_check_keys(args, {"id", "power", "synergy"}, {"id"},
                              error))) {
        return Status::BadArg;
    }
    if (args.count("power") == 0 && args.count("synergy") == 0) {
        return fail(Status::BadArg, error, "ERR ARG");
    }
    string hero_id;
    if (!is_ok(lex_require_id(args.at("id"), hero_id, error))) {
        return Status::BadArg;
    }
    bool set_power = args.count("power") != 0;
    bool set_synergy = args.count("synergy") != 0;
    i64 power = 0;
    i64 synergy = 0;
    if (set_power &&
        !is_ok(lex_decode_int(args.at("power"), 0, 10000, power, error))) {
        return Status::Bounds;
    }
    if (set_synergy &&
        !is_ok(lex_decode_int(args.at("synergy"), 0, 10000, synergy, error))) {
        return Status::Bounds;
    }
    Hero hero;
    if (!is_ok(registry_.update(hero_id, set_power, power, set_synergy,
                                synergy, hero, error))) {
        return Status::NotFound;
    }
    commit("update");
    output.push_back("OK UPDATE id=" + hero.id + " power=" +
                     to_string(hero.power) + " synergy=" +
                     to_string(hero.synergy));
    return Status::Ok;
}

Status Engine::remove_hero(const ArgMap &args, vector<string> &output,
                           string &error) {
    if (!is_ok(ops_check_keys(args, {"id"}, {"id"}, error))) {
        return Status::BadArg;
    }
    string hero_id;
    if (!is_ok(lex_require_id(args.at("id"), hero_id, error))) {
        return Status::BadArg;
    }
    Hero removed;
    if (!is_ok(registry_.remove(hero_id, removed, error))) {
        return Status::NotFound;
    }
    vector<string> dropped;
    for (const auto &entry : parties_) {
        const vector<string> &members = entry.second.members;
        if (find(members.begin(), members.end(), hero_id) != members.end()) {
            dropped.push_back(entry.first);
        }
    }
    for (const string &party_id : dropped) {
        parties_.erase(party_id);
    }
    commit("remove");
    output.push_back("OK REMOVE id=" + hero_id + " parties_dropped=" +
                     to_string(dropped.size()));
    return Status::Ok;
}

Status Engine::evaluate(const ArgMap &args, vector<string> &output,
                        string &error) {
    if (!is_ok(ops_check_keys(args, {"party"}, {"party"}, error))) {
        return Status::BadArg;
    }
    string party_id;
    if (!is_ok(lex_require_id(args.at("party"), party_id, error))) {
        return Status::BadArg;
    }
    auto position = parties_.find(party_id);
    if (position == parties_.end()) {
        return fail(Status::NotFound, error, "ERR NOT_FOUND");
    }
    vector<Hero> heroes;
    for (const string &member : position->second.members) {
        const Hero *hero = reg_find(registry_, member);
        if (hero == nullptr) {
            return fail(Status::NotFound, error, "ERR NOT_FOUND");
        }
        heroes.push_back(*hero);
    }
    ScoreParts parts;
    met_score_components(heroes, parts);
    output.push_back(met_format_eval(party_id, heroes.size(), parts));
    return Status::Ok;
}

Status Engine::rollback(const ArgMap &args, vector<string> &output,
                        string &error) {
    if (!is_ok(ops_check_keys(args, {"step"}, {"step"}, error))) {
        return Status::BadArg;
    }
    i64 target = 0;
    if (!is_ok(lex_decode_int(args.at("step"), 0,
                              journal_.current_step(), target, error))) {
        return Status::Bounds;
    }
    if (!journal_.restore(target, registry_, parties_)) {
        return fail(Status::Bounds, error, "ERR BOUNDS");
    }
    output.push_back("OK ROLLBACK step=" + to_string(target) + " heroes=" +
                     to_string(registry_.size()) + " parties=" +
                     to_string(parties_.size()));
    return Status::Ok;
}

Status Engine::apply(const string &command, const ArgMap &args,
                     vector<string> &output, string &error) {
    if (command == "REGISTER") {
        return register_hero(args, output, error);
    }
    if (command == "FORM") {
        return form_party(args, output, error);
    }
    if (command == "UPDATE") {
        return update_hero(args, output, error);
    }
    if (command == "REMOVE") {
        return remove_hero(args, output, error);
    }
    if (command == "EVAL") {
        return evaluate(args, output, error);
    }
    if (command == "ROLLBACK") {
        return rollback(args, output, error);
    }
    return fail(Status::Unknown, error, "ERR UNKNOWN");
}
