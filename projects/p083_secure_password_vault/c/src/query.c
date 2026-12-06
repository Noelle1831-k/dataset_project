#include "app.h"

static void lower_copy(char *dest, const char *source) {
    size_t index = 0;
    while (source[index] != '\0') {
        char ch = source[index];
        if (ch >= 'A' && ch <= 'Z') {
            dest[index] = (char)(ch + 32);
        } else {
            dest[index] = ch;
        }
        index += 1;
    }
    dest[index] = '\0';
}

static int compare_entries(const void *left_ptr, const void *right_ptr) {
    Entry *left = *(Entry *const *)left_ptr;
    Entry *right = *(Entry *const *)right_ptr;
    if (left->score != right->score) {
        return right->score - left->score;
    }
    return left->eid - right->eid;
}

void cmd_search(Store *store, History *history, char **tokens, int count) {
    Vault *vault;
    Entry *items[MAX_ENTRIES];
    Entry *matches[MAX_ENTRIES];
    char target[SEARCH_MAX + 1];
    int total;
    int found = 0;
    int index;
    (void)history;
    if (count != 3) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_vault_name(tokens[1])) {
        printf("ERR NAME\n");
        return;
    }
    vault = store_find_vault(store, tokens[1]);
    if (vault == NULL) {
        printf("ERR NOVAULT\n");
        return;
    }
    if (!valid_search(tokens[2])) {
        printf("ERR ARG\n");
        return;
    }
    if (strcmp(tokens[2], "*") == 0) {
        target[0] = '\0';
    } else {
        lower_copy(target, tokens[2]);
    }
    total = store_vault_entries(store, tokens[1], items, MAX_ENTRIES);
    for (index = 0; index < total; index += 1) {
        char site_lower[SITE_MAX + 1];
        lower_copy(site_lower, items[index]->site);
        if (target[0] == '\0' || strstr(site_lower, target) != NULL) {
            matches[found] = items[index];
            found += 1;
        }
    }
    qsort(matches, (size_t)found, sizeof(Entry *), compare_entries);
    printf("LIST %d\n", found);
    for (index = 0; index < found; index += 1) {
        printf("E %d %s %d %c\n", matches[index]->eid, matches[index]->site,
               matches[index]->score, matches[index]->grade);
    }
}
