#include "app.h"

static void copy_text(char *dst, const char *src) {
    size_t i = 0;
    while (src[i] != '\0' && i < MAX_TOKEN) {
        dst[i] = src[i];
        i += 1;
    }
    dst[i] = '\0';
}

int score_password(const char *password) {
    int n = (int)strlen(password);
    bool seen[128] = {false};
    int distinct = 0;
    bool lower_flag = false;
    bool upper_flag = false;
    bool digit_flag = false;
    bool symbol_flag = false;
    int i;
    for (i = 0; i < n; i += 1) {
        unsigned char code = (unsigned char)password[i];
        if (code < 128 && !seen[code]) {
            seen[code] = true;
            distinct += 1;
        }
        char ch = password[i];
        if (ch >= 'a' && ch <= 'z') {
            lower_flag = true;
        } else if (ch >= 'A' && ch <= 'Z') {
            upper_flag = true;
        } else if (ch >= '0' && ch <= '9') {
            digit_flag = true;
        } else {
            symbol_flag = true;
        }
    }
    int classes = (lower_flag ? 1 : 0) + (upper_flag ? 1 : 0)
        + (digit_flag ? 1 : 0) + (symbol_flag ? 1 : 0);
    int length_points = n <= 12 ? 4 * n : 48 + 2 * (n - 12);
    int distinct_points = 2 * (distinct < 16 ? distinct : 16);
    int class_points = 6 * classes;
    int repeat_penalty = 3 * (n - distinct);
    int raw = length_points + distinct_points + class_points - repeat_penalty;
    if (raw < 0) {
        return 0;
    }
    if (raw > 100) {
        return 100;
    }
    return raw;
}

int64_t fingerprint_password(const char *password) {
    int64_t total = 0;
    size_t i;
    for (i = 0; password[i] != '\0'; i += 1) {
        total = (total * 131 + (int64_t)(unsigned char)password[i]) % 1000000007LL;
    }
    return total;
}

void entry_build(Entry *entry, int id, const char *service, const char *username,
                 const char *password) {
    entry->id = id;
    copy_text(entry->service, service);
    copy_text(entry->username, username);
    copy_text(entry->password, password);
    entry->score = score_password(entry->password);
    entry->fingerprint = fingerprint_password(entry->password);
}

void entry_copy(Entry *dst, const Entry *src) {
    dst->id = src->id;
    copy_text(dst->service, src->service);
    copy_text(dst->username, src->username);
    copy_text(dst->password, src->password);
    dst->score = src->score;
    dst->fingerprint = src->fingerprint;
}

void vault_init(Vault *vault) {
    vault->items = NULL;
    vault->size = 0;
    vault->capacity = 0;
}

void vault_free(Vault *vault) {
    free(vault->items);
    vault->items = NULL;
    vault->size = 0;
    vault->capacity = 0;
}

int vault_find(const Vault *vault, int id) {
    int i;
    for (i = 0; i < vault->size; i += 1) {
        if (vault->items[i].id == id) {
            return i;
        }
    }
    return -1;
}

Entry *vault_get(Vault *vault, int id) {
    int index = vault_find(vault, id);
    if (index < 0) {
        return NULL;
    }
    return &vault->items[index];
}

bool vault_put(Vault *vault, const Entry *entry) {
    int index = vault_find(vault, entry->id);
    if (index >= 0) {
        entry_copy(&vault->items[index], entry);
        return true;
    }
    if (vault->size >= vault->capacity) {
        int next_capacity = vault->capacity == 0 ? 8 : vault->capacity * 2;
        Entry *grown = (Entry *)realloc(vault->items, (size_t)next_capacity * sizeof(Entry));
        if (grown == NULL) {
            return false;
        }
        vault->items = grown;
        vault->capacity = next_capacity;
    }
    entry_copy(&vault->items[vault->size], entry);
    vault->size += 1;
    return true;
}

void vault_remove(Vault *vault, int id) {
    int index = vault_find(vault, id);
    if (index < 0) {
        return;
    }
    int i;
    for (i = index + 1; i < vault->size; i += 1) {
        vault->items[i - 1] = vault->items[i];
    }
    vault->size -= 1;
}

int vault_count(const Vault *vault) {
    return vault->size;
}
