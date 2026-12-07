#include "common.hpp"

using namespace std;

namespace engine {
namespace {
const vector<string> PROFILE_FIELDS = {"level", "goal", "days", "minutes",
                                        "equipment", "adherence"};

bool is_allowed(const Args &args, const vector<string> &allowed) {
    for (const auto &item : args) {
        if (find(allowed.begin(), allowed.end(), item.first) == allowed.end()) {
            return false;
        }
    }
    return true;
}

bool has_all(const Args &args, const vector<string> &required) {
    for (const string &key : required) {
        if (args.find(key) == args.end()) {
            return false;
        }
    }
    return true;
}

string check_keys(const Args &args, const vector<string> &required,
                  const vector<string> &optional = {}) {
    vector<string> allowed = required;
    allowed.insert(allowed.end(), optional.begin(), optional.end());
    if (!is_allowed(args, allowed)) {
        return "FIELD";
    }
    return has_all(args, required) ? "" : "VALUE";
}

vector<string> only_error(const string &code) {
    return {vector<string>{"ERR " + code}[0]};
}

struct Profile {
    int level = 1;
    int days = 2;
    int minutes = 20;
    string goal;
    string equipment;
};

string decode_profile(const Args &args, Profile &profile) {
    i64 value = 0;
    if (!parse_int(args.at("level"), 1, 5, value)) return "VALUE";
    profile.level = static_cast<int>(value);
    if (!parse_int(args.at("minutes"), 20, 120, value)) return "VALUE";
    profile.minutes = static_cast<int>(value);
    if (!parse_int(args.at("days"), 2, 7, value)) return "VALUE";
    profile.days = static_cast<int>(value);
    if (!parse_choice(args.at("goal"), GOALS, profile.goal)) return "VALUE";
    if (!parse_choice(args.at("equipment"), EQUIPMENTS, profile.equipment)) return "VALUE";
    return "";
}
} // namespace

vector<string> OperationEngine::execute(const string &command, const Args &args) {
    if (command == "REGISTER") return reg_register(args);
    if (command == "UPDATE") return reg_update(args);
    if (command == "REMOVE") return reg_remove(args);
    if (command == "GENERATE") return reg_generate(args);
    if (command == "FILTER") return filter_users(repo_, args);
    if (command == "LEADERBOARD") return leaderboard(repo_, args);
    if (command == "REPORT") return report_user(repo_, args);
    if (command == "ROLLBACK") return reg_rollback(args);
    return {"ERR UNKNOWN"};
}

vector<string> OperationEngine::reg_register(const Args &args) {
    const string code = check_keys(args, {"user", "level", "goal", "days", "minutes",
                                           "equipment"}, {"adherence"});
    if (!code.empty()) return only_error(code);
    if (!valid_id(args.at("user"))) return only_error("VALUE");
    Profile profile;
    const string profile_error = decode_profile(args, profile);
    if (!profile_error.empty()) return only_error(profile_error);
    i64 adherence = 0;
    const string raw_adherence = args.count("adherence") ? args.at("adherence") : "0";
    if (!parse_int(raw_adherence, 0, 100, adherence)) return only_error("VALUE");
    if (repo_.has(args.at("user"))) return only_error("EXISTS");
    journal_.record(repo_, "register");
    repo_.add(create_user(args.at("user"), profile.level, profile.goal, profile.days,
                          profile.minutes, profile.equipment,
                          static_cast<int>(adherence)));
    return {"OK REGISTERED " + args.at("user")};
}

vector<string> OperationEngine::reg_update(const Args &args) {
    const string code = check_keys(args, {"user"}, PROFILE_FIELDS);
    if (!code.empty()) return only_error(code);
    if (args.size() < 2) return only_error("VALUE");
    if (!valid_id(args.at("user"))) return only_error("VALUE");
    User *user = repo_.get(args.at("user"));
    if (user == nullptr) return only_error("NOT_FOUND");

    map<string, i64> numbers;
    map<string, string> words;
    for (const string &field : PROFILE_FIELDS) {
        auto found = args.find(field);
        if (found == args.end()) continue;
        i64 value = 0;
        if (field == "level") {
            if (!parse_int(found->second, 1, 5, value)) return only_error("VALUE");
            numbers[field] = value;
        } else if (field == "days") {
            if (!parse_int(found->second, 2, 7, value)) return only_error("VALUE");
            numbers[field] = value;
        } else if (field == "minutes") {
            if (!parse_int(found->second, 20, 120, value)) return only_error("VALUE");
            numbers[field] = value;
        } else if (field == "adherence") {
            if (!parse_int(found->second, 0, 100, value)) return only_error("VALUE");
            numbers[field] = value;
        } else if (field == "goal") {
            string decoded;
            if (!parse_choice(found->second, GOALS, decoded)) return only_error("VALUE");
            words[field] = decoded;
        } else {
            string decoded;
            if (!parse_choice(found->second, EQUIPMENTS, decoded)) return only_error("VALUE");
            words[field] = decoded;
        }
    }
    journal_.record(repo_, "update");
    bool profile_changed = false;
    for (const auto &item : numbers) {
        if (item.first == "level") user->level = static_cast<int>(item.second);
        else if (item.first == "days") user->days = static_cast<int>(item.second);
        else if (item.first == "minutes") user->minutes = static_cast<int>(item.second);
        else user->adherence = static_cast<int>(item.second);
        if (item.first != "adherence") profile_changed = true;
    }
    for (const auto &item : words) {
        if (item.first == "goal") user->goal = item.second;
        else user->equipment = item.second;
        profile_changed = true;
    }
    if (profile_changed) ++user->revision;
    return {"OK UPDATED " + args.at("user") + " fields=" +
            to_string(numbers.size() + words.size())};
}

vector<string> OperationEngine::reg_remove(const Args &args) {
    const string code = check_keys(args, {"user"});
    if (!code.empty()) return only_error(code);
    if (!valid_id(args.at("user"))) return only_error("VALUE");
    if (!repo_.has(args.at("user"))) return only_error("NOT_FOUND");
    journal_.record(repo_, "remove");
    repo_.remove(args.at("user"));
    return {"OK REMOVED " + args.at("user")};
}

vector<string> OperationEngine::reg_generate(const Args &args) {
    const string code = check_keys(args, {"user"});
    if (!code.empty()) return only_error(code);
    if (!valid_id(args.at("user"))) return only_error("VALUE");
    User *user = repo_.get(args.at("user"));
    if (user == nullptr) return only_error("NOT_FOUND");
    vector<Exercise> pool = eligible_exercises(user->goal, user->level, user->equipment);
    if (pool.empty()) return only_error("EMPTY");
    int count = 2 + (user->minutes >= 60 ? 1 : 0) + (user->level >= 4 ? 1 : 0);
    if (count > 4) count = 4;
    const int seed = seed_of(user->user_id);
    vector<Session> sessions;
    for (int day = 1; day <= user->days; ++day) {
        vector<Exercise> chosen;
        for (int slot = 0; slot < count; ++slot) {
            int index = (seed + 3 * day + 5 * slot) % static_cast<int>(pool.size());
            int hops = 0;
            while (hops < static_cast<int>(pool.size())) {
                bool duplicate = false;
                for (const Exercise &item : chosen) {
                    if (item.code == pool[static_cast<size_t>(index)].code) duplicate = true;
                }
                if (!duplicate) break;
                index = (index + 1) % static_cast<int>(pool.size());
                ++hops;
            }
            chosen.push_back(pool[static_cast<size_t>(index)]);
        }
        Session session;
        session.day = day;
        session.minutes = user->minutes;
        session.load = user->minutes / 10;
        for (const Exercise &item : chosen) {
            session.load += item.load;
            if (!session.routine.empty()) session.routine += "+";
            session.routine += item.code;
        }
        sessions.push_back(session);
    }
    char identifier[16];
    snprintf(identifier, sizeof(identifier), "P%04d", repo_.next_plan);
    const string plan_id(identifier);
    journal_.record(repo_, "generate");
    ++repo_.next_plan;
    Plan plan;
    plan.exists = true;
    plan.plan_id = plan_id;
    plan.revision = user->revision;
    plan.sessions = sessions;
    plan.rest_days = 7 - user->days;
    plan.weekly_minutes = user->minutes * user->days;
    for (const Session &session : sessions) plan.total_load += session.load;
    user->plan = plan;
    vector<string> lines;
    lines.push_back("OK PLAN " + plan_id + " user=" + user->user_id + " sessions=" +
                    to_string(sessions.size()) + " rest=" + to_string(plan.rest_days) +
                    " weekly=" + to_string(plan.weekly_minutes) + " load=" +
                    to_string(plan.total_load));
    for (const Session &session : sessions) {
        lines.push_back("DAY " + to_string(session.day) + " min=" +
                        to_string(session.minutes) + " load=" +
                        to_string(session.load) + " " + session.routine);
    }
    return lines;
}

vector<string> OperationEngine::reg_rollback(const Args &args) {
    const string code = check_keys(args, {}, {"steps"});
    if (!code.empty()) return only_error(code);
    i64 steps = 1;
    const string raw_steps = args.count("steps") ? args.at("steps") : "1";
    if (!parse_int(raw_steps, 1, 20, steps)) return only_error("VALUE");
    const int applied = journal_.rollback(repo_, static_cast<int>(steps));
    if (applied < 0) return only_error("RANGE");
    return {"OK ROLLBACK steps=" + to_string(applied) + " users=" + to_string(repo_.count())};
}
} // namespace engine
