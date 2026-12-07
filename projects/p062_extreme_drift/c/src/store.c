#include "app.h"

void store_put_car(Session *session, const Car *car) {
    int index = 0;
    while (index < session->car_count) {
        if (strcmp(session->cars[index].id, car->id) == 0) {
            session->cars[index] = *car;
            return;
        }
        index += 1;
    }
    if (session->car_count < MAX_CARS) {
        session->cars[session->car_count] = *car;
        session->car_count += 1;
    }
}

Car *store_find_car(Session *session, const char *car_id) {
    int index = 0;
    while (index < session->car_count) {
        if (strcmp(session->cars[index].id, car_id) == 0) {
            return &session->cars[index];
        }
        index += 1;
    }
    return NULL;
}

int store_remove_car(Session *session, const char *car_id, Car *out_car, Run **out_runs, int *out_count) {
    int found = -1;
    int index = 0;
    while (index < session->car_count) {
        if (strcmp(session->cars[index].id, car_id) == 0) {
            found = index;
            break;
        }
        index += 1;
    }
    if (found < 0) {
        return 0;
    }
    *out_car = session->cars[found];
    for (index = found; index < session->car_count - 1; index += 1) {
        session->cars[index] = session->cars[index + 1];
    }
    session->car_count -= 1;
    int matches = 0;
    for (index = 0; index < session->run_count; index += 1) {
        if (strcmp(session->runs[index].car_id, car_id) == 0) {
            matches += 1;
        }
    }
    Run *backup = NULL;
    if (matches > 0) {
        backup = (Run *)malloc(sizeof(Run) * (size_t)matches);
        if (backup != NULL) {
            int target = 0;
            for (index = 0; index < session->run_count; index += 1) {
                if (strcmp(session->runs[index].car_id, car_id) == 0) {
                    backup[target] = session->runs[index];
                    target += 1;
                }
            }
        }
    }
    int kept = 0;
    for (index = 0; index < session->run_count; index += 1) {
        if (strcmp(session->runs[index].car_id, car_id) != 0) {
            session->runs[kept] = session->runs[index];
            kept += 1;
        }
    }
    session->run_count = kept;
    *out_runs = backup;
    *out_count = matches;
    return 1;
}

void store_restore_car(Session *session, const Car *car, const Run *runs, int run_count) {
    store_put_car(session, car);
    int index = 0;
    while (index < run_count && session->run_count < MAX_RUNS) {
        session->runs[session->run_count] = runs[index];
        session->run_count += 1;
        index += 1;
    }
}

Run *store_find_run(Session *session, const char *run_id) {
    int index = 0;
    while (index < session->run_count) {
        if (strcmp(session->runs[index].run_id, run_id) == 0) {
            return &session->runs[index];
        }
        index += 1;
    }
    return NULL;
}

int store_add_run(Session *session, const Run *run) {
    if (session->run_count >= MAX_RUNS) {
        return 0;
    }
    session->runs[session->run_count] = *run;
    session->run_count += 1;
    return 1;
}

int store_remove_run(Session *session, const char *run_id) {
    int found = -1;
    int index = 0;
    while (index < session->run_count) {
        if (strcmp(session->runs[index].run_id, run_id) == 0) {
            found = index;
            break;
        }
        index += 1;
    }
    if (found < 0) {
        return 0;
    }
    for (index = found; index < session->run_count - 1; index += 1) {
        session->runs[index] = session->runs[index + 1];
    }
    session->run_count -= 1;
    return 1;
}
