#include "app.h"

static const char *POOLS[4] = {
    "abcdefghijklmnopqrstuvwxyz",
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ",
    "0123456789",
    "!@#$%^&*()-_=+",
};
static const char *FULL_POOL =
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()-_=+";

static uint32_t next_seed(uint32_t seed) {
    return (seed * 1103515245u + 12345u) & 0x7fffffffu;
}

void cmd_vault(Store *store, History *history, char **tokens, int count) {
    int index;
    int used = 0;
    (void)history;
    if (count != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_vault_name(tokens[1])) {
        printf("ERR NAME\n");
        return;
    }
    if (store_find_vault(store, tokens[1]) != NULL) {
        printf("ERR EXISTS\n");
        return;
    }
    for (index = 0; index < MAX_VAULTS; index += 1) {
        if (store->vaults[index].used) {
            used += 1;
        }
    }
    if (used >= MAX_VAULTS) {
        printf("ERR LIMIT\n");
        return;
    }
    if (store_create_vault(store, tokens[1]) == NULL) {
        printf("ERR LIMIT\n");
        return;
    }
    printf("OK VAULT %s\n", tokens[1]);
}

void cmd_add(Store *store, History *history, char **tokens, int count) {
    Vault *vault;
    Entry *entry;
    int score;
    char grade;
    if (count != 4) {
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
    if (!valid_site(tokens[2])) {
        printf("ERR SITE\n");
        return;
    }
    if (strlen(tokens[3]) < PASSWORD_MIN || strlen(tokens[3]) > PASSWORD_MAX) {
        printf("ERR LEN\n");
        return;
    }
    if (!valid_password(tokens[3])) {
        printf("ERR CHAR\n");
        return;
    }
    if (store_has_site(store, vault, tokens[2])) {
        printf("ERR DUP\n");
        return;
    }
    if (!store_room_in_vault(vault) || store_total_entries(store) >= MAX_ENTRIES) {
        printf("ERR FULL\n");
        return;
    }
    score = score_password(tokens[3]);
    grade = grade_of(score);
    entry = store_insert_entry(store, vault, tokens[2], tokens[3], score, grade);
    if (entry == NULL) {
        printf("ERR FULL\n");
        return;
    }
    history_push(history, "ADD", entry->eid, NULL, 0);
    printf("OK %d %d %c\n", entry->eid, score, grade);
}

void cmd_edit(Store *store, History *history, char **tokens, int count) {
    Entry *entry;
    Entry previous;
    int eid = 0;
    int score;
    char grade;
    if (count != 3) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_uint(tokens[1], 1, 999999999, &eid)) {
        printf("ERR ARG\n");
        return;
    }
    entry = store_find_entry(store, eid);
    if (entry == NULL) {
        printf("ERR NOID\n");
        return;
    }
    if (strlen(tokens[2]) < PASSWORD_MIN || strlen(tokens[2]) > PASSWORD_MAX) {
        printf("ERR LEN\n");
        return;
    }
    if (!valid_password(tokens[2])) {
        printf("ERR CHAR\n");
        return;
    }
    score = score_password(tokens[2]);
    grade = grade_of(score);
    previous = *entry;
    history_push(history, "EDIT", eid, &previous, 1);
    strcpy(entry->password, tokens[2]);
    entry->score = score;
    entry->grade = grade;
    printf("OK %d %d %c\n", eid, score, grade);
}

void cmd_del(Store *store, History *history, char **tokens, int count) {
    Entry *entry;
    Entry removed;
    int eid = 0;
    if (count != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_uint(tokens[1], 1, 999999999, &eid)) {
        printf("ERR ARG\n");
        return;
    }
    entry = store_find_entry(store, eid);
    if (entry == NULL) {
        printf("ERR NOID\n");
        return;
    }
    removed = *entry;
    history_push(history, "DEL", eid, &removed, 1);
    store_drop_entry(store, eid, &removed);
    printf("OK %d\n", eid);
}

void cmd_gen(Store *store, History *history, char **tokens, int count) {
    char output[PASSWORD_MAX + 1];
    int unique_ids[4];
    int needed = 0;
    int length = 0;
    int index;
    int step;
    size_t full_size;
    uint32_t seed;
    (void)history;
    if (count != 3) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_uint(tokens[1], 0, 100000, &length)) {
        printf("ERR ARG\n");
        return;
    }
    if (length < 4 || length > 64) {
        printf("ERR LEN\n");
        return;
    }
    if (!mode_classes(tokens[2], unique_ids, &needed)) {
        printf("ERR MODE\n");
        return;
    }
    if (length < needed) {
        printf("ERR LEN\n");
        return;
    }
    store->gen_seq += 1;
    seed = ((uint32_t)store->gen_seq * 2654435761u + 1013904223u) & 0x7fffffffu;
    full_size = strlen(FULL_POOL);
    for (index = 0; index < length; index += 1) {
        seed = next_seed(seed);
        output[index] = FULL_POOL[seed % full_size];
    }
    step = length / needed;
    for (index = 0; index < needed; index += 1) {
        const char *pool = POOLS[unique_ids[index]];
        size_t pool_size = strlen(pool);
        seed = next_seed(seed);
        output[index * step] = pool[seed % pool_size];
    }
    output[length] = '\0';
    printf("OK %s\n", output);
}
