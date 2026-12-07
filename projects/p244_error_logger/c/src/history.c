#include "app.h"

void history_init(History *hist) {
    hist->depth = 0;
    hist->nentries = 0;
    hist->seq = 0;
}

void history_push(History *hist, const char *action, int id, const Inverse *inv) {
    hist->seq += 1;
    if (hist->nentries >= HISTORY_CAP) {
        memmove(&hist->entries[0], &hist->entries[1],
                sizeof(Entry) * (size_t)(HISTORY_CAP - 1));
        hist->nentries = HISTORY_CAP - 1;
    }
    hist->entries[hist->nentries].seq = hist->seq;
    snprintf(hist->entries[hist->nentries].action, sizeof(hist->entries[0].action), "%s", action);
    hist->entries[hist->nentries].id = id;
    hist->nentries += 1;
    if (inv == NULL) {
        return;
    }
    if (hist->depth >= UNDO_CAP) {
        memmove(&hist->stack[0], &hist->stack[1],
                sizeof(Inverse) * (size_t)(UNDO_CAP - 1));
        hist->depth = UNDO_CAP - 1;
    }
    hist->stack[hist->depth] = *inv;
    hist->depth += 1;
}

int history_depth(const History *hist) {
    return hist->depth;
}

int history_record(Store *store, int rid, const char *tag, int add_mode) {
    Record *rec = store_get(store, rid);
    int i = 0;
    int at = -1;
    if (rec == NULL) {
        return 0;
    }
    for (i = 0; i < rec->ntags; i += 1) {
        if (strcmp(rec->tags[i], tag) == 0) {
            at = i;
            break;
        }
    }
    if (add_mode) {
        if (at >= 0) {
            return 1;
        }
        if (rec->ntags >= MAX_TAGS) {
            return 0;
        }
        snprintf(rec->tags[rec->ntags], MAX_TAG_LEN, "%s", tag);
        rec->ntags += 1;
        return 1;
    }
    if (at < 0) {
        return 0;
    }
    for (i = at; i + 1 < rec->ntags; i += 1) {
        snprintf(rec->tags[i], MAX_TAG_LEN, "%s", rec->tags[i + 1]);
    }
    rec->ntags -= 1;
    return 1;
}

int apply_inverse(Store *store, const Inverse *inv) {
    Record dropped;
    Record *rec = NULL;
    if (strcmp(inv->op, "DEL") == 0) {
        memset(&dropped, 0, sizeof(dropped));
        store_drop(store, inv->id, &dropped);
        return 1;
    }
    if (strcmp(inv->op, "RESTORE") == 0) {
        store_put(store, &inv->rec);
        return 1;
    }
    if (strcmp(inv->op, "FIELDS") == 0) {
        rec = store_get(store, inv->id);
        if (rec == NULL) {
            return 0;
        }
        snprintf(rec->sev, MAX_SEV, "%s", inv->sev);
        rec->ts = inv->ts;
        snprintf(rec->msg, MAX_MSG, "%s", inv->msg);
        return 1;
    }
    if (strcmp(inv->op, "STATUS") == 0) {
        rec = store_get(store, inv->id);
        if (rec == NULL) {
            return 0;
        }
        snprintf(rec->status, 16, "%s", inv->status);
        return 1;
    }
    return 0;
}

void cmd_undo(Store *store, History *hist, char **tokens, int ntokens) {
    Inverse inv;
    int ok = 0;
    if (ntokens != 1 || strcmp(tokens[0], "UNDO") != 0) {
        printf("ERR ARG\n");
        return;
    }
    while (hist->depth > 0) {
        inv = hist->stack[hist->depth - 1];
        hist->depth -= 1;
        if (strcmp(inv.op, "RMTAG") == 0) {
            ok = history_record(store, inv.id, inv.tag, 0);
        } else if (strcmp(inv.op, "ADDTAG") == 0) {
            ok = history_record(store, inv.id, inv.tag, 1);
        } else {
            ok = apply_inverse(store, &inv);
        }
        if (ok) {
            printf("UNDO %s %d\n", inv.op, inv.id);
            return;
        }
    }
    printf("ERR EMPTY\n");
}

void cmd_history(const History *hist, char **tokens, int ntokens) {
    long long limit = 0;
    int index = 0;
    int shown = 0;
    if (ntokens != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_int_token(tokens[1], &limit) || limit < 1 || limit > 500) {
        printf("ERR ARG\n");
        return;
    }
    index = hist->nentries - 1;
    shown = 0;
    if ((long long)hist->nentries < limit) {
        shown = hist->nentries;
    } else {
        shown = (int)limit;
    }
    printf("HIST %d\n", shown);
    shown = 0;
    while (index >= 0 && (long long)shown < limit) {
        printf("%d %s %d\n", hist->entries[index].seq, hist->entries[index].action,
               hist->entries[index].id);
        index -= 1;
        shown += 1;
    }
}

void cmd_depth(const History *hist) {
    printf("DEPTH %d\n", history_depth(hist));
}
