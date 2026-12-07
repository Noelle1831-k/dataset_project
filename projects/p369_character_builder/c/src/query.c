#include "app.h"

int char_matches(const Character *ch, const char *race, const char *klass) {
    if (race[0] != '\0' && strcmp(ch->race, race) != 0) {
        return 0;
    }
    if (klass[0] != '\0' && strcmp(ch->klass, klass) != 0) {
        return 0;
    }
    return 1;
}

void cmd_get(Store *store, char tokens[MAX_TOKENS][TOKEN_LEN], int ntokens) {
    Character *ch = NULL;
    long long score = 0;
    long long power = 0;
    if (ntokens != 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (!is_word_tok(tokens[1], 16)) {
        printf("ERR ARGS\n");
        return;
    }
    ch = store_lookup(store, tokens[1]);
    if (ch == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    score = char_score(ch);
    power = char_power(ch);
    printf("CHAR %s %s %s %s %d %d %d %d %d %lld %lld %d %lld\n",
           ch->cid, ch->name, ch->race, ch->klass, ch->level, ch->strv,
           ch->dexv, ch->intv, ch->vitv, score, power, ch->eqcount,
           store->points);
}

void cmd_list(Store *store, char tokens[MAX_TOKENS][TOKEN_LEN], int ntokens) {
    char race[16];
    char klass[16];
    int listed = 0;
    int i = 0;
    race[0] = '\0';
    klass[0] = '\0';
    if (ntokens == 2) {
        if (race_index(tokens[1]) >= 0) {
            memcpy(race, tokens[1], strlen(tokens[1]) + 1);
        } else if (class_index(tokens[1]) >= 0) {
            memcpy(klass, tokens[1], strlen(tokens[1]) + 1);
        } else {
            printf("ERR ARGS\n");
            return;
        }
    } else if (ntokens == 3) {
        if (race_index(tokens[1]) < 0 || class_index(tokens[2]) < 0) {
            printf("ERR ARGS\n");
            return;
        }
        memcpy(race, tokens[1], strlen(tokens[1]) + 1);
        memcpy(klass, tokens[2], strlen(tokens[2]) + 1);
    } else if (ntokens > 3) {
        printf("ERR ARGS\n");
        return;
    }
    for (i = 0; i < store->count; i += 1) {
        const Character *ch = store->items[i];
        if (!char_matches(ch, race, klass)) {
            continue;
        }
        listed += 1;
    }
    printf("LIST %d\n", listed);
    for (i = 0; i < store->count; i += 1) {
        const Character *ch = store->items[i];
        if (!char_matches(ch, race, klass)) {
            continue;
        }
        printf("ROW %s %lld %lld %d\n", ch->cid, char_score(ch),
               char_power(ch), ch->level);
    }
}
