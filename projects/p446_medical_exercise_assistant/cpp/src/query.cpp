#include "app.hpp"

using namespace std;

static bool exercise_before(const Exercise* left, const Exercise* right) {
    if (left->name != right->name) {
        return left->name < right->name;
    }
    return left->id < right->id;
}

vector<string> list_exercises(Store& store, const string& condition) {
    vector<Exercise*> selected;
    for (size_t i = 0; i < store.exercises.size(); ++i) {
        Exercise& exercise = store.exercises[i];
        if (condition.empty() || exercise.condition == condition) {
            selected.push_back(&exercise);
        }
    }
    sort(selected.begin(), selected.end(), exercise_before);
    vector<string> lines;
    for (size_t i = 0; i < selected.size(); ++i) {
        Exercise* exercise = selected[i];
        string line = "EX " + to_string(exercise->id) + " " + exercise->name + " " +
            exercise->condition + " " + to_string(exercise->difficulty) + " " +
            to_string(exercise->target_reps) + " " +
            to_string(exercise->target_minutes);
        lines.push_back(line);
    }
    return lines;
}

int prescription_count(Store& store) {
    return static_cast<int>(store.prescriptions.size());
}
