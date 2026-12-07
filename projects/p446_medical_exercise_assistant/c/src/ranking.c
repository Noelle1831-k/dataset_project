#include "app.h"

int capped_percent(long long numerator, long long denominator) {
    long long value = 0;
    if (denominator <= 0) {
        return 0;
    }
    value = numerator * 100;
    if (value >= denominator * 100) {
        return 100;
    }
    return (int)(value / denominator);
}

void ranking_metrics(const Prescription *record, const Exercise *exercise,
                     int *completion, int *form, int *duration, int *score) {
    int sessions = record->sessions;
    *completion = capped_percent(sessions, record->weekly_target);
    *form = 0;
    *duration = 0;
    if (sessions > 0) {
        *form = capped_percent(record->total_reps,
                               (long long)sessions * exercise->target_reps);
        *duration = capped_percent(record->total_minutes,
                                   (long long)sessions * exercise->target_minutes);
    }
    *score = ((*completion) * 50 + (*form) * 30 + (*duration) * 20) / 100;
}

static int compare_cards(const void *left, const void *right) {
    const RankCard *a = (const RankCard *)left;
    const RankCard *b = (const RankCard *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->completion != b->completion) {
        return a->completion > b->completion ? -1 : 1;
    }
    if (a->form != b->form) {
        return a->form > b->form ? -1 : 1;
    }
    if (a->exercise_id < b->exercise_id) {
        return -1;
    }
    if (a->exercise_id > b->exercise_id) {
        return 1;
    }
    return 0;
}

void ranking_print(Store *store, const char *patient) {
    RankCard cards[MAX_PRESCRIPTIONS];
    int count = 0;
    int index = 0;
    if (!query_patient_exists(store, patient)) {
        printf("ERR NO_PATIENT\n");
        return;
    }
    while (index < store->prescription_count) {
        Prescription *record = &store->prescriptions[index];
        Exercise *exercise = NULL;
        if (strcmp(record->patient, patient) != 0) {
            index++;
            continue;
        }
        exercise = find_exercise(store, record->exercise_id);
        if (exercise == NULL) {
            index++;
            continue;
        }
        memset(&cards[count], 0, sizeof(RankCard));
        cards[count].exercise_id = record->exercise_id;
        strncpy(cards[count].name, exercise->name, WORD_SIZE - 1);
        ranking_metrics(record, exercise, &cards[count].completion,
                        &cards[count].form, &cards[count].duration,
                        &cards[count].score);
        count++;
        index++;
    }
    if (count == 0) {
        printf("ERR NO_PRESCRIPTIONS\n");
        return;
    }
    qsort(cards, (size_t)count, sizeof(RankCard), compare_cards);
    index = 0;
    while (index < count) {
        printf("RANK %d %d %s %d %d %d %d\n", index + 1, cards[index].exercise_id,
               cards[index].name, cards[index].score, cards[index].completion,
               cards[index].form, cards[index].duration);
        index++;
    }
}
