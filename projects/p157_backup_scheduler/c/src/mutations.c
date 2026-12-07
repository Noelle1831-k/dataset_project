#include "app.h"

static const char *DESTINATIONS[] = {"LOCAL", "EXTERNAL", "CLOUD"};
static const char *FREQUENCIES[] = {"DAILY", "WEEKLY", "MONTHLY"};

int add_job(Store *store, char **args, int argc, char *err) {
    Job job;
    int id;
    int priority;
    int size;
    char name[25];
    char dest[10];
    char freq[10];
    if (argc != 6) {
        strcpy(err, "ERR SYNTAX");
        return 0;
    }
    if (!parse_int_token(args[0], 1, 1000000, &id, err)) {
        return 0;
    }
    if (!parse_name(args[1], name, sizeof(name), err)) {
        return 0;
    }
    if (!parse_enum(args[2], DESTINATIONS, 3, dest, sizeof(dest), err)) {
        return 0;
    }
    if (!parse_enum(args[3], FREQUENCIES, 3, freq, sizeof(freq), err)) {
        return 0;
    }
    if (!parse_int_token(args[4], 1, 5, &priority, err)) {
        return 0;
    }
    if (!parse_int_token(args[5], 0, 1000000, &size, err)) {
        return 0;
    }
    if (store_find(store, id) != NULL) {
        strcpy(err, "ERR DUPLICATE");
        return 0;
    }
    job.id = id;
    snprintf(job.name, sizeof(job.name), "%s", name);
    snprintf(job.dest, sizeof(job.dest), "%s", dest);
    snprintf(job.freq, sizeof(job.freq), "%s", freq);
    job.priority = priority;
    job.size = size;
    job.enabled = 1;
    job.last_day = -1;
    if (!store_insert(store, &job)) {
        strcpy(err, "ERR SYNTAX");
        return 0;
    }
    err[0] = '\0';
    return 1;
}

int update_job(Store *store, char **args, int argc, char *err) {
    Job *job;
    int id;
    int number;
    char field[16];
    char name[25];
    char dest[10];
    char freq[10];
    if (argc != 3) {
        strcpy(err, "ERR SYNTAX");
        return 0;
    }
    if (!parse_int_token(args[0], 1, 1000000, &id, err)) {
        return 0;
    }
    job = store_find(store, id);
    if (job == NULL) {
        strcpy(err, "ERR NOT_FOUND");
        return 0;
    }
    upper_copy(args[1], field, sizeof(field));
    if (strcmp(field, "NAME") != 0 && strcmp(field, "DEST") != 0 &&
        strcmp(field, "FREQ") != 0 && strcmp(field, "PRIORITY") != 0 &&
        strcmp(field, "SIZE") != 0) {
        strcpy(err, "ERR RANGE");
        return 0;
    }
    if (strcmp(field, "NAME") == 0) {
        if (!parse_name(args[2], name, sizeof(name), err)) {
            return 0;
        }
        snprintf(job->name, sizeof(job->name), "%s", name);
    } else if (strcmp(field, "DEST") == 0) {
        if (!parse_enum(args[2], DESTINATIONS, 3, dest, sizeof(dest), err)) {
            return 0;
        }
        snprintf(job->dest, sizeof(job->dest), "%s", dest);
    } else if (strcmp(field, "FREQ") == 0) {
        if (!parse_enum(args[2], FREQUENCIES, 3, freq, sizeof(freq), err)) {
            return 0;
        }
        snprintf(job->freq, sizeof(job->freq), "%s", freq);
    } else if (strcmp(field, "PRIORITY") == 0) {
        if (!parse_int_token(args[2], 1, 5, &number, err)) {
            return 0;
        }
        job->priority = number;
    } else {
        if (!parse_int_token(args[2], 0, 1000000, &number, err)) {
            return 0;
        }
        job->size = number;
    }
    err[0] = '\0';
    return 1;
}

int delete_job(Store *store, char **args, int argc, char *err) {
    int id;
    if (argc != 1) {
        strcpy(err, "ERR SYNTAX");
        return 0;
    }
    if (!parse_int_token(args[0], 1, 1000000, &id, err)) {
        return 0;
    }
    if (!store_remove(store, id)) {
        strcpy(err, "ERR NOT_FOUND");
        return 0;
    }
    err[0] = '\0';
    return 1;
}

int toggle_job(Store *store, char **args, int argc, char *err) {
    Job *job;
    int id;
    if (argc != 1) {
        strcpy(err, "ERR SYNTAX");
        return 0;
    }
    if (!parse_int_token(args[0], 1, 1000000, &id, err)) {
        return 0;
    }
    job = store_find(store, id);
    if (job == NULL) {
        strcpy(err, "ERR NOT_FOUND");
        return 0;
    }
    job->enabled = job->enabled == 1 ? 0 : 1;
    err[0] = '\0';
    return 1;
}

int plan_jobs(Store *store, int day, int capacity, int *used,
              Job **runs, int max_runs) {
    Job **selected;
    int selected_count = 0;
    int run_count = 0;
    *used = 0;
    selected = due_jobs(store, day, &selected_count);
    for (int i = 0; i < selected_count; i += 1) {
        Job *job = selected[i];
        if (job->size > capacity - *used) {
            continue;
        }
        job->last_day = day;
        *used += job->size;
        if (run_count < max_runs) {
            runs[run_count] = job;
        }
        run_count += 1;
    }
    free(selected);
    return run_count;
}
