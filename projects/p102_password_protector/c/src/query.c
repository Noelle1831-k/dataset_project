#include "app.h"

static int count_same_password(const Vault *vault, const Entry *target) {
    int matches = 0;
    int i;
    for (i = 0; i < vault->size; i += 1) {
        if (strcmp(vault->items[i].password, target->password) == 0) {
            matches += 1;
        }
    }
    return matches;
}

void risk_flags(const Vault *vault, const Entry *entry, char *out, size_t cap) {
    char flags[3] = {0, 0, 0};
    int length = 0;
    if (entry->score < 50) {
        flags[length] = 'W';
        length += 1;
    }
    if (count_same_password(vault, entry) > 1) {
        flags[length] = 'R';
        length += 1;
    }
    if (length == 0) {
        snprintf(out, cap, "-");
    } else {
        flags[length] = '\0';
        snprintf(out, cap, "%s", flags);
    }
}

void show_account(Vault *vault, int id, char *out, size_t cap) {
    Entry *entry = vault_get(vault, id);
    if (entry == NULL) {
        snprintf(out, cap, "ERR NOT_FOUND");
        return;
    }
    char flags[4];
    risk_flags(vault, entry, flags, sizeof(flags));
    snprintf(out, cap, "ACCOUNT %d %s %s ******** %d %s",
             entry->id, entry->service, entry->username, entry->score, flags);
}

static int compare_entry_id(const void *left, const void *right) {
    const Entry *a = (const Entry *)left;
    const Entry *b = (const Entry *)right;
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

static bool filter_match(const Entry *entry, int min_score, const char *prefix) {
    if (entry->score < min_score) {
        return false;
    }
    if (prefix != NULL && strncmp(entry->service, prefix, strlen(prefix)) != 0) {
        return false;
    }
    return true;
}

void list_accounts(Vault *vault, int min_score, const char *prefix) {
    Entry *ordered = NULL;
    if (vault->size > 0) {
        ordered = (Entry *)malloc((size_t)vault->size * sizeof(Entry));
        if (ordered == NULL) {
            printf("ERR ARG\n");
            return;
        }
        int i;
        for (i = 0; i < vault->size; i += 1) {
            entry_copy(&ordered[i], &vault->items[i]);
        }
        qsort(ordered, (size_t)vault->size, sizeof(Entry), compare_entry_id);
    }
    int selected = 0;
    int i;
    for (i = 0; i < vault->size; i += 1) {
        if (filter_match(&ordered[i], min_score, prefix)) {
            selected += 1;
        }
    }
    printf("LIST %d\n", selected);
    for (i = 0; i < vault->size; i += 1) {
        if (!filter_match(&ordered[i], min_score, prefix)) {
            continue;
        }
        char flags[4];
        risk_flags(vault, &ordered[i], flags, sizeof(flags));
        printf("ITEM %d %s %s %d %s\n", ordered[i].id, ordered[i].service,
               ordered[i].username, ordered[i].score, flags);
    }
    free(ordered);
}
