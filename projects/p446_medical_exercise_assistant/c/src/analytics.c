#include "app.h"

int analytics_average(Store *store) {
    long long total = 0;
    int count = 0;
    int index = 0;
    while (index < store->prescription_count) {
        Prescription *record = &store->prescriptions[index];
        Exercise *exercise = find_exercise(store, record->exercise_id);
        if (exercise != NULL) {
            int completion = 0;
            int form = 0;
            int duration = 0;
            int score = 0;
            ranking_metrics(record, exercise, &completion, &form, &duration, &score);
            total += score;
            count++;
        }
        index++;
    }
    if (count == 0) {
        return 0;
    }
    return (int)(total / count);
}

void analytics_print(Store *store) {
    printf("STATS ex=%d patients=%d prescriptions=%d sessions=%d avg=%d\n",
           store->exercise_count, patient_count(store),
           query_prescription_count(store), session_count(store),
           analytics_average(store));
}
