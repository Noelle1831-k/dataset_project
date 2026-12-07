#include "app.hpp"

using namespace std;

int Store::athlete_count() const {
  return static_cast<int>(athletes.size());
}

int Store::exercise_count() const {
  return static_cast<int>(exercises.size());
}

int Store::injury_count() const {
  return static_cast<int>(injuries.size());
}

Athlete *get_athlete(Store &state, const string &aid) {
  map<string, Athlete>::iterator found = state.athletes.find(aid);
  if (found == state.athletes.end()) {
    return NULL;
  }
  return &found->second;
}

Exercise *get_exercise(Store &state, const string &eid) {
  map<string, Exercise>::iterator found = state.exercises.find(eid);
  if (found == state.exercises.end()) {
    return NULL;
  }
  return &found->second;
}

Injury *get_injury(Store &state, const string &iid) {
  map<string, Injury>::iterator found = state.injuries.find(iid);
  if (found == state.injuries.end()) {
    return NULL;
  }
  return &found->second;
}

void remove_athlete(Store &state, const string &aid) {
  state.athletes.erase(aid);
}

void remove_exercise(Store &state, const string &eid) {
  state.exercises.erase(eid);
}

void remove_injury(Store &state, const string &iid) {
  state.injuries.erase(iid);
}

vector<Injury *> injuries_of(Store &state, const string &aid) {
  vector<Injury *> selected;
  for (map<string, Injury>::iterator it = state.injuries.begin(); it != state.injuries.end(); ++it) {
    if (it->second.aid != aid) {
      continue;
    }
    selected.push_back(&it->second);
  }
  return selected;
}

vector<Athlete *> athletes_of(Store &state, const string &sport) {
  vector<Athlete *> selected;
  for (map<string, Athlete>::iterator it = state.athletes.begin(); it != state.athletes.end(); ++it) {
    if (it->second.sport != sport) {
      continue;
    }
    selected.push_back(&it->second);
  }
  return selected;
}

vector<Exercise *> exercises_of(Store &state, const string &sport) {
  vector<Exercise *> selected;
  for (map<string, Exercise>::iterator it = state.exercises.begin(); it != state.exercises.end(); ++it) {
    if (it->second.sport != sport) {
      continue;
    }
    selected.push_back(&it->second);
  }
  return selected;
}
