#pragma once

#include <map>
#include <string>
#include <vector>

struct Profile {
    std::string uid;
    int level = 0;
    std::string goal;
    int minutes = 0;
};

struct Exercise {
    std::string eid;
    std::string name;
    std::string category;
    int intensity = 0;
    int duration = 0;
};

struct Log {
    std::string uid;
    std::string eid;
    int day = 0;
    int minutes = 0;
};

struct HistoryEntry {
    std::string kind;
    std::string uid;
    bool existed = false;
    Profile old_profile;
    std::string eid;
    Log log;
};

struct Store {
    std::map<std::string, Profile> profiles;
    std::map<std::string, Exercise> exercises;
    std::vector<Log> logs;
    std::vector<HistoryEntry> history;
};

struct ListQuery {
    std::string uid;
    std::string category;
};

struct PlanItem {
    std::string eid;
    int duration = 0;
};

struct Plan {
    std::string uid;
    std::vector<PlanItem> items;
    int total = 0;
    int rest_days = 0;
};

struct Stats {
    std::string uid;
    int sessions = 0;
    int total = 0;
    int average = 0;
    int streak = 0;
    int active_days = 0;
    int cat_strength = 0;
    int cat_cardio = 0;
    int cat_mobility = 0;
    std::string favorite_eid = "-";
    int favorite_minutes = 0;
};

namespace parser {
std::vector<std::string> tokenize(const std::string &line);
bool valid_id(const std::string &token);
bool valid_name(const std::string &token);
int parse_int(const std::string &token, bool &ok);
int in_range(const std::string &token, int low, int high, bool &ok);
bool parse_profile(const std::vector<std::string> &args, Profile &out, std::string &error);
bool parse_add(const std::vector<std::string> &args, Exercise &out, std::string &error);
bool parse_log(const std::vector<std::string> &args, Log &out, std::string &error);
bool parse_list(const std::vector<std::string> &args, ListQuery &out, std::string &error);
}

namespace storelib {
Profile *find_profile(Store &store, const std::string &uid);
Exercise *find_exercise(Store &store, const std::string &eid);
bool require_profile(Store &store, const std::string &uid, Profile *&out, std::string &error);
bool require_exercise(Store &store, const std::string &eid, Exercise *&out, std::string &error);
void put_profile(Store &store, const Profile &profile);
void put_exercise(Store &store, const Exercise &exercise);
std::vector<Exercise> all_exercises(Store &store);
void append_log(Store &store, const Log &log);
bool remove_matching_log(Store &store, const Log &wanted);
}

namespace history {
void record_profile(Store &store, const std::string &uid, bool existed, const Profile *old_profile);
void record_add(Store &store, const std::string &eid);
void record_log(Store &store, const Log &log);
bool undo_last(Store &store, std::string &kind, std::string &error);
}

namespace mutations {
bool save_profile(Store &store, const Profile &spec, std::string &error);
bool add_exercise(Store &store, const Exercise &spec, std::string &error);
bool log_session(Store &store, const Log &spec, Log &saved, std::string &error);
}

namespace query {
std::string category_of(Store &store, const std::string &eid);
std::vector<Log> list_sessions(Store &store, const std::string &uid, const std::string &category, int &total);
std::vector<Log> collect_for_user(Store &store, const std::string &uid);
}

namespace ranking {
int goal_weight(const std::string &goal, const std::string &category);
int exercise_score(const Profile &profile, const Exercise &exercise);
std::vector<Exercise> order_candidates(const Profile &profile, std::vector<Exercise> exercises);
Plan plan_for_profile(Store &store, const std::string &uid, const Profile &profile);
}

namespace analytics {
int longest_streak(const std::vector<int> &days);
void favorite_exercise(const std::vector<Log> &logs, std::string &eid, int &minutes);
Stats compute_stats(Store &store, const std::string &uid);
}
