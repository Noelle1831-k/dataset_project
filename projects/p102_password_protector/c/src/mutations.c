#include "app.h"

void add_account(Vault *vault, History *history, char tokens[][TOKEN_SIZE],
                 int count, char *out, size_t cap) {
    if (count != 5) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    int id = 0;
    if (!parse_int_token(tokens[1], 1, MAX_ID, &id)
            || !is_token(tokens[2]) || !is_token(tokens[3]) || !is_token(tokens[4])) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    if (vault_find(vault, id) >= 0) {
        snprintf(out, cap, "ERR DUP_ID");
        return;
    }
    Entry entry;
    entry_build(&entry, id, tokens[2], tokens[3], tokens[4]);
    if (!history_record(history, id, NULL) || !vault_put(vault, &entry)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    snprintf(out, cap, "OK ADD %d %d", id, entry.score);
}

void update_account(Vault *vault, History *history, char tokens[][TOKEN_SIZE],
                    int count, char *out, size_t cap) {
    if (count != 4) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    int id = 0;
    if (!parse_int_token(tokens[1], 1, MAX_ID, &id) || !is_token(tokens[3])) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    Entry *old = vault_get(vault, id);
    if (old == NULL) {
        snprintf(out, cap, "ERR NOT_FOUND");
        return;
    }
    const char *field = tokens[2];
    if (strcmp(field, "service") != 0 && strcmp(field, "user") != 0
            && strcmp(field, "password") != 0) {
        snprintf(out, cap, "ERR FIELD");
        return;
    }
    Entry replacement;
    entry_copy(&replacement, old);
    if (strcmp(field, "service") == 0) {
        snprintf(replacement.service, sizeof(replacement.service), "%s", tokens[3]);
    } else if (strcmp(field, "user") == 0) {
        snprintf(replacement.username, sizeof(replacement.username), "%s", tokens[3]);
    } else {
        snprintf(replacement.password, sizeof(replacement.password), "%s", tokens[3]);
        replacement.score = score_password(tokens[3]);
        replacement.fingerprint = fingerprint_password(tokens[3]);
    }
    if (!history_record(history, id, old) || !vault_put(vault, &replacement)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    snprintf(out, cap, "OK UPDATE %d %d", id, replacement.score);
}

void delete_account(Vault *vault, History *history, char tokens[][TOKEN_SIZE],
                    int count, char *out, size_t cap) {
    if (count != 2) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    int id = 0;
    if (!parse_int_token(tokens[1], 1, MAX_ID, &id)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    Entry *old = vault_get(vault, id);
    if (old == NULL) {
        snprintf(out, cap, "ERR NOT_FOUND");
        return;
    }
    if (!history_record(history, id, old)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    vault_remove(vault, id);
    snprintf(out, cap, "OK DEL %d", id);
}
