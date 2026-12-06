#include "app.h"

KeyResult candidate_score(const int *notes, int length, int tonic,
                          const char *mode) {
    int steps[7];
    int scale[7];
    int score = 0;
    int inside = 0;
    int confidence = 0;
    int index;
    int step_index;
    KeyResult result;
    if (strcmp(mode, "major") == 0) {
        int major_values[7] = {0, 2, 4, 5, 7, 9, 11};
        for (index = 0; index < 7; index += 1) {
            steps[index] = major_values[index];
        }
    } else {
        int minor_values[7] = {0, 2, 3, 5, 7, 8, 10};
        for (index = 0; index < 7; index += 1) {
            steps[index] = minor_values[index];
        }
    }
    for (step_index = 0; step_index < 7; step_index += 1) {
        scale[step_index] = (tonic + steps[step_index]) % 12;
    }
    for (index = 0; index < length; index += 1) {
        int note = notes[index];
        int matched = 0;
        for (step_index = 0; step_index < 7; step_index += 1) {
            if (note == scale[step_index]) {
                matched = 1;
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
    if (score > 0) {
        confidence = (score * 10000) / (130 * length);
        if (confidence > 10000) {
            confidence = 10000;
        }
    }
    result.ident = 0;
    result.tonic = tonic;
    snprintf(result.mode, sizeof(result.mode), "%s", mode);
    result.score = score;
    result.confidence = confidence;
    result.inside = inside;
    result.total_notes = length;
    return result;
}

KeyResult analyze_notes(const int *notes, int length) {
    KeyResult best;
    int has_best = 0;
    int tonic;
    int turn;
    for (tonic = 0; tonic < 12; tonic += 1) {
        for (turn = 0; turn < 2; turn += 1) {
            const char *mode = turn == 0 ? "major" : "minor";
            KeyResult candidate = candidate_score(notes, length, tonic, mode);
            if (!has_best || candidate.score > best.score) {
                best = candidate;
                has_best = 1;
            }
        }
    }
    return best;
}

static int compare_results(const void *left_ptr, const void *right_ptr) {
    const KeyResult *left = (const KeyResult *)left_ptr;
    const KeyResult *right = (const KeyResult *)right_ptr;
    if (left->confidence != right->confidence) {
        return right->confidence - left->confidence;
    }
    if (left->score != right->score) {
        return right->score - left->score;
    }
    if (left->ident < right->ident) {
        return -1;
    }
    if (left->ident > right->ident) {
        return 1;
    }
    return 0;
}

KeyResult *rank_collections(Store *store, int limit, int *count_out) {
    Session **sessions;
    KeyResult *ranked;
    int count = 0;
    int index;
    sessions = collect_sessions(store, &count);
    *count_out = 0;
    if (count == 0) {
        return NULL;
    }
    ranked = (KeyResult *)malloc((size_t)count * sizeof(KeyResult));
    if (ranked == NULL) {
        free(sessions);
        return NULL;
    }
    for (index = 0; index < count; index += 1) {
        ranked[index] = analyze_notes(sessions[index]->notes,
                                      sessions[index]->length);
        ranked[index].ident = sessions[index]->ident;
    }
    qsort(ranked, (size_t)count, sizeof(KeyResult), compare_results);
    if (limit < count) {
        count = limit;
    }
    *count_out = count;
    free(sessions);
    return ranked;
}

void format_key(const KeyResult *result, char *output, size_t capacity) {
    snprintf(output, capacity, "%s %s %d %d %d/%d",
             pitch_name(result->tonic), result->mode, result->confidence,
             result->score, result->inside, result->total_notes);
}
