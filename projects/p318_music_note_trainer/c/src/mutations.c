#include "app.h"

int add_exercise(Store *store, History *history, int id, int note,
                 int interval, int difficulty, char *result, size_t size) {
    Exercise item = {id, note, interval, difficulty, 0, 0};
    if (!store_add(store, &item)) {
        snprintf(result, size, "ERR DUP_ID");
        return 0;
    }
    history_record_add(history, id);
    snprintf(result, size, "OK ADD %d", id);
    return 1;
}

int answer_exercise(Store *store, History *history, int id, int pitch,
                    char *result, size_t size) {
    Exercise *item = store_get(store, id);
    if (item == NULL) {
        snprintf(result, size, "ERR MISSING");
        return 0;
    }
    history_record_answer(history, item);
    item->attempts += 1;
    int correct = is_correct_answer(item, pitch);
    if (correct) {
        item->correct += 1;
    }
    const char *status = correct ? "CORRECT" : "WRONG";
    snprintf(result, size, "OK ANSWER %d %s %d %d", id, status,
             item->attempts, item->correct);
    return 1;
}

int update_exercise(Store *store, History *history, int id, int note,
                    int interval, int difficulty, char *result, size_t size) {
    Exercise *item = store_get(store, id);
    if (item == NULL) {
        snprintf(result, size, "ERR MISSING");
        return 0;
    }
    history_record_update(history, item);
    item->note = note;
    item->interval = interval;
    item->difficulty = difficulty;
    snprintf(result, size, "OK UPDATE %d", id);
    return 1;
}

int delete_exercise(Store *store, History *history, int id,
                    char *result, size_t size) {
    Exercise *item = store_get(store, id);
    if (item == NULL) {
        snprintf(result, size, "ERR MISSING");
        return 0;
    }
    history_record_delete(history, item);
    store_remove(store, id);
    snprintf(result, size, "OK DELETE %d", id);
    return 1;
}
