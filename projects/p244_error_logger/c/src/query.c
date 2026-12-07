#include "app.h"

void cmd_get(Store *store, char **tokens, int ntokens) {
    int rid = 0;
    int i = 0;
    Record *rec = NULL;
    char tags[MAX_TAGS * MAX_TAG_LEN + MAX_TAGS];
    char part[MAX_TAG_LEN + 2];
    if (ntokens != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_pos_id(tokens[1], &rid)) {
        printf("ERR ID\n");
        return;
    }
    rec = store_get(store, rid);
    if (rec == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    if (rec->ntags == 0) {
        snprintf(tags, sizeof(tags), "-");
    } else {
        tags[0] = '\0';
        for (i = 0; i < rec->ntags; i += 1) {
            if (i > 0) {
                strncat(tags, ",", sizeof(tags) - strlen(tags) - 1);
            }
            snprintf(part, sizeof(part), "%s", rec->tags[i]);
            strncat(tags, part, sizeof(tags) - strlen(tags) - 1);
        }
    }
    printf("ID %d %s %s %s %lld %s %d %s %s\n", rid, rec->project, rec->module, rec->sev,
           rec->ts, rec->status, rec->ntags, tags, rec->msg);
}

void cmd_query(Store *store, char **tokens, int ntokens) {
    int ids[MAX_RECORDS];
    int total = 0;
    int i = 0;
    Record *rec = NULL;
    if (ntokens != 5) {
        printf("ERR ARG\n");
        return;
    }
    if (strcmp(tokens[1], "*") != 0 && !valid_slug(tokens[1], 32)) {
        printf("ERR PROJ\n");
        return;
    }
    if (strcmp(tokens[2], "*") != 0 && severity_weight(tokens[2]) < 1) {
        printf("ERR SEV\n");
        return;
    }
    if (strcmp(tokens[3], "*") != 0 && !valid_status(tokens[3])) {
        printf("ERR STATE\n");
        return;
    }
    if (strcmp(tokens[4], "*") != 0 && !valid_tag(tokens[4])) {
        printf("ERR TAG\n");
        return;
    }
    total = store_filter_ids(store, tokens[1], tokens[2], tokens[3], tokens[4], ids);
    printf("COUNT %d\n", total);
    for (i = 0; i < total; i += 1) {
        rec = store_get(store, ids[i]);
        printf("%d %s %lld %s\n", ids[i], rec->sev, rec->ts, rec->status);
    }
}

int match_record(const Record *rec, const char *project, const char *sev,
                 const char *status) {
    if (strcmp(project, "*") != 0 && strcmp(rec->project, project) != 0) {
        return 0;
    }
    if (strcmp(sev, "*") != 0 && strcmp(rec->sev, sev) != 0) {
        return 0;
    }
    if (strcmp(status, "*") != 0 && strcmp(rec->status, status) != 0) {
        return 0;
    }
    return 1;
}

int scan_open(Store *store, const char *project, int *out) {
    int ids[MAX_RECORDS];
    int total = 0;
    int found = 0;
    int i = 0;
    Record *rec = NULL;
    total = store_ids(store, ids);
    for (i = 0; i < total; i += 1) {
        rec = store_get(store, ids[i]);
        if (strcmp(rec->status, "open") != 0) {
            continue;
        }
        if (!match_record(rec, project, "*", "*")) {
            continue;
        }
        out[found] = ids[i];
        found += 1;
    }
    return found;
}
