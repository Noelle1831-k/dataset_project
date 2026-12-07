#pragma once

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Exercise {
    int id;
    std::string name;
    std::string condition;
    int difficulty;
    int target_reps;
    int target_minutes;
};

struct Prescription {
    std::string patient;
    int exercise_id;
    int weekly_target;
    int sessions;
    int total_reps;
    int total_minutes;
};

struct Snapshot {
    std::string action;
    std::vector<Exercise> exercises;
    std::vector<Prescription> prescriptions;
};

struct RankResult {
    std::string error;
    std::vector<std::string> lines;
};

struct Store {
    std::vector<Exercise> exercises;
    std::vector<Prescription> prescriptions;
    std::vector<Snapshot> history;
};

std::vector<std::string> split_line(const std::string& line);
bool parse_integer(const std::string& text, int low, int high, int& value);
bool valid_word(const std::string& text, int maximum = 32);
bool valid_condition(const std::string& text);
bool parse_exercise(const std::vector<std::string>& tokens, Exercise& exercise);

Exercise* find_exercise(Store& store, int exercise_id);
Prescription* find_prescription(Store& store, const std::string& patient, int exercise_id);
bool remove_prescription(Store& store, const std::string& patient, int exercise_id);
bool patient_exists(Store& store, const std::string& patient);
int patient_count(Store& store);
int session_count(Store& store);

void history_capture(Store& store, const std::string& action);
std::string history_undo(Store& store);

std::string add_exercise(Store& store, const Exercise& exercise);
std::string update_exercise(Store& store, int exercise_id, int difficulty, int reps, int minutes);
std::string delete_exercise(Store& store, int exercise_id);
std::string prescribe(Store& store, const std::string& patient, int exercise_id, int weekly);
std::string log_session(Store& store, const std::string& patient, int exercise_id, int reps, int minutes);

std::vector<std::string> list_exercises(Store& store, const std::string& condition);
int prescription_count(Store& store);

int capped_percent(long long numerator, long long denominator);
void ranking_metrics(const Prescription& record, const Exercise& exercise,
                     int& completion, int& form, int& duration, int& score);
RankResult rank_patient(Store& store, const std::string& patient);

int average_score(Store& store);
std::string stats_line(Store& store);

std::vector<std::string> route_command(Store& store, const std::vector<std::string>& tokens);
