#include "app.hpp"

using namespace std;

KeyResult candidate_score(const vector<int> &notes, int tonic,
                          const string &mode) {
    vector<int> steps;
    if (mode == "major") {
        int major_values[7] = {0, 2, 4, 5, 7, 9, 11};
        for (int index = 0; index < 7; index += 1) {
            steps.push_back(major_values[index]);
        }
    } else {
        int minor_values[7] = {0, 2, 3, 5, 7, 8, 10};
        for (int index = 0; index < 7; index += 1) {
            steps.push_back(minor_values[index]);
        }
    }
    vector<int> scale;
    for (int step : steps) {
        scale.push_back((tonic + step) % 12);
    }
    int score = 0;
    int inside = 0;
    for (int note : notes) {
        bool matched = false;
        for (int degree : scale) {
            if (note == degree) {
                matched = true;
                break;
            }
        }
        if (matched) {
            score += 100;
            inside += 1;
        } else {
            score -= 45;
        }
        if (note == tonic) {
            score += 30;
        }
        if (note == (tonic + 7) % 12) {
            score += 15;
        }
    }
    int confidence = 0;
    if (score > 0) {
        confidence = (score * 10000) / (130 * static_cast<int>(notes.size()));
        if (confidence > 10000) {
            confidence = 10000;
        }
    }
    KeyResult result;
    result.ident = 0;
    result.tonic = tonic;
    result.mode = mode;
    result.score = score;
    result.confidence = confidence;
    result.inside = inside;
    result.total_notes = static_cast<int>(notes.size());
    return result;
}

KeyResult analyze(const vector<int> &notes) {
    KeyResult best;
    bool has_best = false;
    for (int tonic = 0; tonic < 12; tonic += 1) {
        for (int turn = 0; turn < 2; turn += 1) {
            string mode = turn == 0 ? "major" : "minor";
            KeyResult candidate = candidate_score(notes, tonic, mode);
            if (!has_best || candidate.score > best.score) {
                best = candidate;
                has_best = true;
            }
        }
    }
    return best;
}

vector<KeyResult> rank_collections(Store &store, int limit) {
    vector<KeyResult> ranked;
    vector<Session> sessions = collect(store);
    for (const Session &session : sessions) {
        KeyResult result = analyze(session.notes);
        result.ident = session.ident;
        ranked.push_back(result);
    }
    sort(ranked.begin(), ranked.end(), [](const KeyResult &left,
                                          const KeyResult &right) {
        if (left.confidence != right.confidence) {
            return left.confidence > right.confidence;
        }
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return left.ident < right.ident;
    });
    if (limit < static_cast<int>(ranked.size())) {
        ranked.resize(static_cast<size_t>(limit));
    }
    return ranked;
}

string format_key(const KeyResult &result) {
    string output = pitch_name(result.tonic);
    output += " " + result.mode;
    output += " " + to_string(result.confidence);
    output += " " + to_string(result.score);
    output += " " + to_string(result.inside);
    output += "/" + to_string(result.total_notes);
    return output;
}
