#include "app.h"

static const char *DESTINATIONS[] = {"LOCAL", "EXTERNAL", "CLOUD"};
static const char *FREQUENCIES[] = {"DAILY", "WEEKLY", "MONTHLY"};

static void add_selected(Job **out, int max_out, int *count, Job *job) {
    if (*count < max_out) {
        out[*count] = job;
    }
    *count += 1;
}

int query_filter(Store *store, char **args, int argc, Job **out,
                 int max_out, int *out_count, char *err) {
    char mode[16];
    char wanted[10];
    int enabled;
    int matched = 0;
    if (argc == 0) {
        strcpy(err, "ERR SYNTAX");
        return 0;
    }
    upper_copy(args[0], mode, sizeof(mode));
    if (strcmp(mode, "ALL") == 0) {
        if (argc != 1) {
            strcpy(err, "ERR SYNTAX");
            return 0;
        }
        for (int i = 0; i < store->count; i += 1) {
            add_selected(out, max_out, &matched, &store->jobs[i]);
        }
        *out_count = matched;
        err[0] = '\0';
        return 1;
    }
    if (strcmp(mode, "DEST") != 0 && strcmp(mode, "FREQ") != 0 &&
        strcmp(mode, "NAME") != 0 && strcmp(mode, "ENABLED") != 0) {
        strcpy(err, "ERR SYNTAX");
        return 0;
    }
    if (argc != 2) {
        strcpy(err, "ERR SYNTAX");
        return 0;
    }
    if (strcmp(mode, "DEST") == 0) {
        if (!parse_enum(args[1], DESTINATIONS, 3, wanted, sizeof(wanted), err)) {
            return 0;
        }
        for (int i = 0; i < store->count; i += 1) {
            Job *job = &store->jobs[i];
            if (strcmp(job->dest, wanted) == 0) {
                add_selected(out, max_out, &matched, job);
            }
        }
    } else if (strcmp(mode, "FREQ") == 0) {
        if (!parse_enum(args[1], FREQUENCIES, 3, wanted, sizeof(wanted), err)) {
            return 0;
        }
        for (int i = 0; i < store->count; i += 1) {
            Job *job = &store->jobs[i];
            if (strcmp(job->freq, wanted) == 0) {
                add_selected(out, max_out, &matched, job);
            }
        }
    } else if (strcmp(mode, "ENABLED") == 0) {
        if (!parse_int_token(args[1], 0, 1, &enabled, err)) {
            return 0;
        }
        for (int i = 0; i < store->count; i += 1) {
            Job *job = &store->jobs[i];
            if (job->enabled == enabled) {
                add_selected(out, max_out, &matched, job);
            }
        }
    } else {
        for (int i = 0; i < store->count; i += 1) {
            Job *job = &store->jobs[i];
            if (strstr(job->name, args[1]) != NULL) {
                add_selected(out, max_out, &matched, job);
            }
        }
    }
    *out_count = matched;
    err[0] = '\0';
    return 1;
}

void query_print(Job **jobs, int count) {
    printf("JOBS %d\n", count);
    for (int i = 0; i < count; i += 1) {
        Job *job = jobs[i];
        printf("JOB %d %s %s %s %d %d %d %d\n", job->id, job->name,
               job->dest, job->freq, job->priority, job->size,
               job->enabled, job->last_day);
    }
}
