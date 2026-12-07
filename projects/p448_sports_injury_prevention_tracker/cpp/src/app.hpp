#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

const int MAX_EXERCISES = 128;
const int MAX_HISTORY = 200;

struct Athlete {
  std::string aid;
  std::string name;
  std::string sport;
  int age;
  int level;
  int plan_secs;
  int plan_value;
};

struct Exercise {
  std::string eid;
  std::string name;
  std::string sport;
  int secs;
  int load;
};

struct Injury {
  std::string iid;
  std::string aid;
  std::string kind;
  int severity;
  int days;
  int recovery;
};

struct Store {
  std::map<std::string, Athlete> athletes;
  std::map<std::string, Exercise> exercises;
  std::map<std::string, Injury> injuries;
  int athlete_count() const;
  int exercise_count() const;
  int injury_count() const;
};

struct HistoryEntry {
  std::string kind;
  std::string id;
  int prev1;
  int prev2;
};

struct History {
  std::vector<HistoryEntry> entries;
  void push(const HistoryEntry &entry);
  bool pop(HistoryEntry &out);
  void clear();
};

struct Summary {
  int count;
  int avg_sev;
  int days;
  int avg_rec;
};

struct Plan {
  std::vector<std::string> ids;
  int secs;
  int value;
};

// parser.cpp
std::vector<std::string> tokenize(const std::string &line);
bool is_name(const std::string &token);
bool parse_int(const std::string &token, int low, int high, int &out);
std::string command_of(const std::vector<std::string> &tokens);
std::string join_ids(const std::vector<std::string> &ids);

// store.cpp
Athlete *get_athlete(Store &state, const std::string &aid);
Exercise *get_exercise(Store &state, const std::string &eid);
Injury *get_injury(Store &state, const std::string &iid);
void remove_athlete(Store &state, const std::string &aid);
void remove_exercise(Store &state, const std::string &eid);
void remove_injury(Store &state, const std::string &iid);
std::vector<Injury *> injuries_of(Store &state, const std::string &aid);
std::vector<Athlete *> athletes_of(Store &state, const std::string &sport);
std::vector<Exercise *> exercises_of(Store &state, const std::string &sport);

// analytics.cpp
Summary summarize(const std::vector<Injury *> &records);
int score_of(const Athlete &athlete, const std::vector<Injury *> &records);
std::string stats_line(Store &state);

// ranking.cpp
Plan select_plan(Store &state, const Athlete &athlete, int budget);
std::vector<std::pair<int, std::string> > rank_scores(Store &state, const std::string &sport, int limit);
std::string rank_line(Store &state, const std::vector<std::string> &tokens);

// mutations.cpp
std::string create_athlete(Store &state, History &hist, const std::vector<std::string> &tokens);
std::string create_exercise(Store &state, History &hist, const std::vector<std::string> &tokens);
std::string log_injury(Store &state, History &hist, const std::vector<std::string> &tokens);
std::string update_progress(Store &state, History &hist, const std::vector<std::string> &tokens);
std::string plan_routine(Store &state, History &hist, const std::vector<std::string> &tokens);

// query.cpp
std::string status_line(Store &state, const std::vector<std::string> &tokens);
std::string list_athletes(Store &state, const std::vector<std::string> &tokens);

// history.cpp
std::string undo(Store &state, History &hist);

// main.cpp
std::string dispatch(Store &state, History &hist, const std::vector<std::string> &tokens);

#endif
