#include "app.h"

typedef int (*Handler)(Store *store, History *history,
                       char tokens[][MAX_TOKEN], int ntok);

static int fail(const char *code) {
    printf("%s\n", code);
    return 0;
}

static int cmd_add(Store *store, History *history, char tokens[][MAX_TOKEN],
                   int ntok) {
    if (ntok != 6) {
        return fail("ERR SYNTAX");
    }
    if (!is_id(tokens[1])) {
        return fail("ERR ID");
    }
    if (!is_lang(tokens[2])) {
        return fail("ERR LANG");
    }
    if (!is_word(tokens[3], 2, 24)) {
        return fail("ERR WORD");
    }
    if (!is_group(tokens[4])) {
        return fail("ERR GROUP");
    }
    if (!is_word(tokens[5], 1, 24)) {
        return fail("ERR WORD");
    }
    Frame frame;
    const char *err = add_verb(store, tokens[1], tokens[2], tokens[3],
                               tokens[4], tokens[5], &frame);
    if (err != NULL) {
        return fail(err);
    }
    history_record(history, &frame);
    printf("OK ADD %s\n", tokens[1]);
    return 0;
}

static int cmd_set(Store *store, History *history, char tokens[][MAX_TOKEN],
                   int ntok) {
    if (ntok != 4) {
        return fail("ERR SYNTAX");
    }
    if (!is_id(tokens[1])) {
        return fail("ERR ID");
    }
    if (!is_key(tokens[2])) {
        return fail("ERR KEY");
    }
    const char *key = tokens[2];
    const char *value = tokens[3];
    if (strcmp(key, "group") == 0) {
        if (!is_group(value)) {
            return fail("ERR GROUP");
        }
    } else if (strcmp(key, "inf") == 0) {
        if (!is_word(value, 2, 24)) {
            return fail("ERR WORD");
        }
    } else if (!is_word(value, 1, 24)) {
        return fail("ERR WORD");
    }
    Frame frame;
    const char *err = set_field(store, tokens[1], key, value, &frame);
    if (err != NULL) {
        return fail(err);
    }
    history_record(history, &frame);
    printf("OK SET %s %s\n", tokens[1], key);
    return 0;
}

static int cmd_ovr(Store *store, History *history, char tokens[][MAX_TOKEN],
                   int ntok) {
    if (ntok != 5) {
        return fail("ERR SYNTAX");
    }
    if (!is_id(tokens[1])) {
        return fail("ERR ID");
    }
    if (!is_tense(tokens[2])) {
        return fail("ERR TENSE");
    }
    if (!is_person(tokens[3])) {
        return fail("ERR PERSON");
    }
    if (!is_word(tokens[4], 1, 24)) {
        return fail("ERR WORD");
    }
    Frame frame;
    const char *err = set_override(store, tokens[1], tokens[2], tokens[3],
                                   tokens[4], &frame);
    if (err != NULL) {
        return fail(err);
    }
    history_record(history, &frame);
    printf("OK OVR %s %s %s\n", tokens[1], tokens[2], tokens[3]);
    return 0;
}

static int cmd_del(Store *store, History *history, char tokens[][MAX_TOKEN],
                   int ntok) {
    if (ntok != 2) {
        return fail("ERR SYNTAX");
    }
    if (!is_id(tokens[1])) {
        return fail("ERR ID");
    }
    Frame frame;
    const char *err = delete_verb(store, tokens[1], &frame);
    if (err != NULL) {
        return fail(err);
    }
    history_record(history, &frame);
    printf("OK DEL %s\n", tokens[1]);
    return 0;
}

static int cmd_undo(Store *store, History *history, char tokens[][MAX_TOKEN],
                    int ntok) {
    (void)tokens;
    if (ntok != 1) {
        return fail("ERR SYNTAX");
    }
    Frame frame;
    if (!history_undo(history, store, &frame)) {
        return fail("ERR NO_UNDO");
    }
    printf("OK UNDO %s %s\n", frame.op, frame.id);
    return 0;
}

static int cmd_conj(Store *store, History *history, char tokens[][MAX_TOKEN],
                    int ntok) {
    (void)history;
    if (ntok != 4) {
        return fail("ERR SYNTAX");
    }
    if (!is_id(tokens[1])) {
        return fail("ERR ID");
    }
    if (!is_tense(tokens[2])) {
        return fail("ERR TENSE");
    }
    if (!is_person(tokens[3])) {
        return fail("ERR PERSON");
    }
    Verb *verb = store_find(store, tokens[1]);
    if (verb == NULL) {
        return fail("ERR NOTFOUND");
    }
    char form[MAX_FORM];
    if (!resolve_form(verb, tokens[2], tokens[3], form)) {
        return fail("ERR ARG");
    }
    printf("FORM %s %s %s %s\n", tokens[1], tokens[2], tokens[3], form);
    return 0;
}

static int cmd_list(Store *store, History *history, char tokens[][MAX_TOKEN],
                    int ntok) {
    (void)history;
    if (ntok < 3 || ntok > 4) {
        return fail("ERR SYNTAX");
    }
    if (strcmp(tokens[1], "*") != 0 && !is_lang(tokens[1])) {
        return fail("ERR LANG");
    }
    if (strcmp(tokens[2], "*") != 0 && !is_group(tokens[2])) {
        return fail("ERR GROUP");
    }
    const char *prefix = "";
    if (ntok == 4) {
        prefix = tokens[3];
        if (!is_word(prefix, 1, 24)) {
            return fail("ERR WORD");
        }
    }
    int picked[MAX_VERBS];
    int n = filter_verbs(store, tokens[1], tokens[2], prefix, picked);
    printf("COUNT %d\n", n);
    for (int i = 0; i < n; i += 1) {
        const Verb *verb = &store->items[picked[i]];
        printf("%s %s %s %s %s\n", verb->vid, verb->lang, verb->inf,
               verb->group, verb->stem);
    }
    return 0;
}

static int cmd_rank(Store *store, History *history, char tokens[][MAX_TOKEN],
                    int ntok) {
    (void)history;
    if (ntok != 4) {
        return fail("ERR SYNTAX");
    }
    if (!is_tense(tokens[1])) {
        return fail("ERR TENSE");
    }
    if (!is_person(tokens[2])) {
        return fail("ERR PERSON");
    }
    int k = 0;
    if (!parse_range(tokens[3], 1, 100, &k)) {
        return fail("ERR ARG");
    }
    static RankRow rows[MAX_ROWS];
    int n = rank_verbs(store, tokens[1], tokens[2], k, rows);
    printf("RANKED %d\n", n);
    for (int i = 0; i < n; i += 1) {
        printf("%d %s %d %s\n", i + 1, rows[i].vid, rows[i].score,
               rows[i].form);
    }
    return 0;
}

static int cmd_stats(Store *store, History *history, char tokens[][MAX_TOKEN],
                     int ntok) {
    (void)history;
    if (ntok > 2) {
        return fail("ERR SYNTAX");
    }
    const char *lang = "*";
    if (ntok == 2) {
        lang = tokens[1];
        if (strcmp(lang, "*") != 0 && !is_lang(lang)) {
            return fail("ERR LANG");
        }
    }
    render(store, lang);
    return 0;
}

static const struct {
    const char *name;
    Handler fn;
} ROUTES[] = {
    {"ADD", cmd_add},
    {"SET", cmd_set},
    {"OVR", cmd_ovr},
    {"DEL", cmd_del},
    {"UNDO", cmd_undo},
    {"CONJ", cmd_conj},
    {"LIST", cmd_list},
    {"RANK", cmd_rank},
    {"STATS", cmd_stats},
};

int main(void) {
    static Store store;
    static History history;
    char line[MAX_LINE];
    char tokens[MAX_TOKENS][MAX_TOKEN];
    store_init(&store);
    history_init(&history);
    while (fgets(line, MAX_LINE, stdin) != NULL) {
        int ntok = split_tokens(line, tokens, MAX_TOKENS);
        if (ntok == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        Handler fn = NULL;
        for (size_t i = 0; i < sizeof(ROUTES) / sizeof(ROUTES[0]); i += 1) {
            if (strcmp(ROUTES[i].name, tokens[0]) == 0) {
                fn = ROUTES[i].fn;
                break;
            }
        }
        if (fn == NULL) {
            fail("ERR SYNTAX");
            continue;
        }
        fn(&store, &history, tokens, ntok);
    }
    return 0;
}
