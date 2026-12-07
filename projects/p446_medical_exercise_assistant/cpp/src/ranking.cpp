#include "app.hpp"

using namespace std;

struct Candidate {
    int exercise_id;
    string name;
    int score;
    int completion;
    int form;
    int duration;
};

int capped_percent(long long numerator, long long denominator) {
    if (denominator <= 0) {
        return 0;
    }
    long long value = numerator * 100;
    if (value >= denominator * 100) {
        return 100;
    }
    return static_cast<int>(value / denominator);
}

void ranking_metrics(const Prescription& record, const Exercise& exercise,
                     int& completion, int& form, int& duration, int& score) {
    int sessions = record.sessions;
    completion = capped_percent(sessions, record.weekly_target);
    form = 0;
    duration = 0;
    if (sessions > 0) {
        form = capped_percent(record.total_reps,
                              static_cast<long long>(sessions) * exercise.target_reps);
        duration = capped_percent(record.total_minutes,
                                  static_cast<long long>(sessions) * exercise.target_minutes);
    }
    score = (completion * 50 + form * 30 + duration * 20) / 100;
}

static bool candidate_before(const Candidate& left, const Candidate& right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.completion != right.completion) {
        return left.completion > right.completion;
    }
    if (left.form != right.form) {
        return left.form > right.form;
    }
    return left.exercise_id < right.exercise_id;
}

RankResult rank_patient(Store& store, const string& patient) {
    RankResult result;
    if (!patient_exists(store, patient)) {
        result.error = "ERR NO_PATIENT";
        return result;
    }
    vector<Candidate> candidates;
    for (size_t i = 0; i < store.prescriptions.size(); ++i) {
        Prescription& record = store.prescriptions[i];
        if (record.patient != patient) {
            continue;
        }
        Exercise* exercise = find_exercise(store, record.exercise_id);
        if (exercise == nullptr) {
            continue;
        }
        Candidate candidate;
        candidate.exercise_id = record.exercise_id;
        candidate.name = exercise->name;
        ranking_metrics(record, *exercise, candidate.completion, candidate.form,
                        candidate.duration, candidate.score);
        candidates.push_back(candidate);
    }
    if (candidates.empty()) {
        result.error = "ERR NO_PRESCRIPTIONS";
        return result;
    }
    sort(candidates.begin(), candidates.end(), candidate_before);
    for (size_t i = 0; i < candidates.size(); ++i) {
        Candidate& item = candidates[i];
        string line = "RANK " + to_string(i + 1) + " " + to_string(item.exercise_id) +
            " " + item.name + " " + to_string(item.score) + " " +
            to_string(item.completion) + " " + to_string(item.form) + " " +
            to_string(item.duration);
        result.lines.push_back(line);
    }
    return result;
}
