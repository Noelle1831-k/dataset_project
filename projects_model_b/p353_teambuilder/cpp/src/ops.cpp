#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::register_team(const map<string, string>& args) {
    ensure_keys(args, {"team", "name", "budget"});
    string team_id = decode_ident(args, "team", true);
    string name = decode_ident(args, "name", true);
    i64 budget = decode_int(args, "budget", true, 0, 0, 1000000);
    if (registry_.team(team_id) != nullptr) {
        throw EngineError(Status::Conflict);
    }
    journal_.record(registry_);
    registry_.add_team(make_team(team_id, name, budget));
    return {"OK REGISTERED team=" + team_id + " name=" + name +
            " budget=" + to_string(budget)};
}

vector<string> OperationEngine::recruit(const map<string, string>& args) {
    ensure_keys(args, {"team", "athlete", "role", "skill", "stamina", "salary"});
    string team_id = decode_ident(args, "team", true);
    string athlete_id = decode_ident(args, "athlete", true);
    string role = decode_choice(args, "role", {"guard", "wing", "post"});
    i64 skill = decode_int(args, "skill", true, 0, 0, 100);
    i64 stamina = decode_int(args, "stamina", true, 0, 0, 100);
    i64 salary = decode_int(args, "salary", true, 0, 0, 100000);
    Team* team = registry_.team(team_id);
    if (team == nullptr) {
        throw EngineError(Status::NotFound);
    }
    if (registry_.athlete(athlete_id) != nullptr) {
        throw EngineError(Status::Conflict);
    }
    if (team->budget < salary) {
        throw EngineError(Status::Budget);
    }
    journal_.record(registry_);
    team->budget -= salary;
    registry_.add_athlete(make_athlete(athlete_id, team_id, role,
                                       skill, stamina, salary));
    return {"OK RECRUITED athlete=" + athlete_id + " team=" + team_id +
            " role=" + role + " skill=" + to_string(skill) +
            " stamina=" + to_string(stamina) + " salary=" + to_string(salary)};
}

vector<string> OperationEngine::train(const map<string, string>& args) {
    ensure_keys(args, {"team", "athlete", "drill"});
    string team_id = decode_ident(args, "team", true);
    string athlete_id = decode_ident(args, "athlete", true);
    string drill = decode_choice(args, "drill", {"offense", "defense", "condition"});
    Team* team = registry_.team(team_id);
    Athlete* athlete = registry_.athlete(athlete_id);
    if (team == nullptr || athlete == nullptr || athlete->team != team_id) {
        throw EngineError(Status::NotFound);
    }
    if (team->budget < 10) {
        throw EngineError(Status::Budget);
    }
    i64 skill = 0;
    i64 stamina = 0;
    apply_drill(*athlete, drill, skill, stamina);
    journal_.record(registry_);
    athlete->skill = skill;
    athlete->stamina = stamina;
    team->budget -= 10;
    return {"OK TRAINED athlete=" + athlete_id + " skill=" + to_string(skill) +
            " stamina=" + to_string(stamina) + " budget=" + to_string(team->budget)};
}

static string choose_winner(const string& home_id, const string& away_id,
                            i64 home_score, i64 away_score,
                            const vector<Athlete>& home_roster,
                            const vector<Athlete>& away_roster) {
    if (home_score != away_score) {
        return home_score > away_score ? home_id : away_id;
    }
    i64 home_stamina = total_stamina(home_roster);
    i64 away_stamina = total_stamina(away_roster);
    if (home_stamina != away_stamina) {
        return home_stamina > away_stamina ? home_id : away_id;
    }
    i64 home_skill = total_skill(home_roster);
    i64 away_skill = total_skill(away_roster);
    if (home_skill != away_skill) {
        return home_skill > away_skill ? home_id : away_id;
    }
    return home_id < away_id ? home_id : away_id;
}

vector<string> OperationEngine::match(const map<string, string>& args) {
    ensure_keys(args, {"home", "away"});
    string home_id = decode_ident(args, "home", true);
    string away_id = decode_ident(args, "away", true);
    if (home_id == away_id) {
        throw EngineError(Status::BadArg);
    }
    Team* home = registry_.team(home_id);
    Team* away = registry_.team(away_id);
    if (home == nullptr || away == nullptr) {
        throw EngineError(Status::NotFound);
    }
    vector<Athlete> home_roster = registry_.roster(*home);
    vector<Athlete> away_roster = registry_.roster(*away);
    if (home_roster.size() < 3 || away_roster.size() < 3) {
        throw EngineError(Status::Empty);
    }
    journal_.record(registry_);
    i64 home_power = team_power(*home, home_roster);
    i64 away_power = team_power(*away, away_roster);
    i64 home_score = 5 + home_power / 10;
    i64 away_score = away_power / 10;
    string winner = choose_winner(home_id, away_id, home_score, away_score,
                                  home_roster, away_roster);
    if (winner == home_id) {
        home->wins += 1;
        away->losses += 1;
    } else {
        away->wins += 1;
        home->losses += 1;
    }
    return {"OK MATCH home=" + home_id + " away=" + away_id +
            " score=" + to_string(home_score) + "-" + to_string(away_score) +
            " winner=" + winner + " power_home=" + to_string(home_power) +
            " power_away=" + to_string(away_power)};
}

vector<string> OperationEngine::rollback(const map<string, string>& args) {
    ensure_keys(args, {"steps"});
    i64 steps = decode_int(args, "steps", true, 0, 1, 1000);
    size_t restored = journal_.rollback(registry_, static_cast<size_t>(steps));
    return {"OK ROLLBACK steps=" + to_string(steps) + " restored=" +
            to_string(restored) + " history=" + to_string(journal_.size())};
}
