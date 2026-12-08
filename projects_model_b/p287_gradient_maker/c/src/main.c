#include "common.h"

#define LINE_SIZE 512
#define KEY_COUNT(array) ((int)(sizeof(array) / sizeof(array[0])))

typedef struct {
    const char *name;
    const char *const *allowed;
    int allowed_count;
} Command;

static const char *const DEFINE_KEYS[] = {"id", "type", "angle"};
static const char *const STOP_KEYS[] = {"id", "at", "color", "alpha"};
static const char *const UPDATE_KEYS[] = {"id", "type", "angle", "opacity"};
static const char *const REMOVE_KEYS[] = {"id"};
static const char *const SAMPLE_KEYS[] = {"id", "at"};
static const char *const ROLLBACK_KEYS[] = {"n"};

static const Command COMMANDS[] = {
    {"DEFINE", DEFINE_KEYS, KEY_COUNT(DEFINE_KEYS)},
    {"STOP", STOP_KEYS, KEY_COUNT(STOP_KEYS)},
    {"UPDATE", UPDATE_KEYS, KEY_COUNT(UPDATE_KEYS)},
    {"REMOVE", REMOVE_KEYS, KEY_COUNT(REMOVE_KEYS)},
    {"SAMPLE", SAMPLE_KEYS, KEY_COUNT(SAMPLE_KEYS)},
    {"ROLLBACK", ROLLBACK_KEYS, KEY_COUNT(ROLLBACK_KEYS)},
};

static const Command *find_command(const char *keyword) {
    int count = KEY_COUNT(COMMANDS);
    for (int i = 0; i < count; i++) {
        if (strcmp(COMMANDS[i].name, keyword) == 0) {
            return &COMMANDS[i];
        }
    }
    return NULL;
}

static StatusCode dispatch(const char *keyword, Registry *registry, Journal *journal,
                            const FieldMap *fields, char *out, size_t size) {
    if (strcmp(keyword, "DEFINE") == 0) {
        return ops_define(registry, journal, fields, out, size);
    }
    if (strcmp(keyword, "STOP") == 0) {
        return ops_stop(registry, journal, fields, out, size);
    }
    if (strcmp(keyword, "UPDATE") == 0) {
        return ops_update(registry, journal, fields, out, size);
    }
    if (strcmp(keyword, "REMOVE") == 0) {
        return ops_remove(registry, journal, fields, out, size);
    }
    if (strcmp(keyword, "SAMPLE") == 0) {
        return ops_sample(registry, journal, fields, out, size);
    }
    return ops_rollback(registry, journal, fields, out, size);
}

int main(void) {
    Registry registry;
    Journal journal;
    char line[LINE_SIZE];
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char keyword[16];
        char *tokens[GM_MAX_TOKENS];
        int token_count = lex_split(line, keyword, sizeof(keyword), tokens, GM_MAX_TOKENS);
        if (keyword[0] == '\0') {
            continue;
        }
        if (strcmp(keyword, "EXIT") == 0 || strcmp(keyword, "QUIT") == 0) {
            break;
        }
        char out[GM_OUT_SIZE];
        StatusCode status = ST_OK;
        if (strcmp(keyword, "FILTER") == 0) {
            FieldMap fields;
            status = lex_fields(tokens, token_count, FILTER_KEYS, FILTER_KEYS_COUNT, &fields);
            Query query;
            if (status == ST_OK) {
                status = srch_parse(&fields, &query);
            }
            if (status == ST_OK) {
                const Gradient *candidates[GM_MAX_ENTITIES];
                const Gradient *rows[GM_MAX_ENTITIES];
                int count = reg_all(&registry, candidates, GM_MAX_ENTITIES);
                int kept = srch_apply(candidates, count, &query, rows, GM_MAX_ENTITIES);
                if (strcmp(query.mode, "stats") == 0) {
                    met_render_stats(rows, kept, out, sizeof(out));
                } else {
                    met_render_rows(rows, kept, out, sizeof(out));
                }
            }
        } else {
            const Command *command = find_command(keyword);
            if (command == NULL) {
                status = ST_BAD_CMD;
            } else {
                FieldMap fields;
                status = lex_fields(tokens, token_count, command->allowed, command->allowed_count, &fields);
                if (status == ST_OK) {
                    status = dispatch(keyword, &registry, &journal, &fields, out, sizeof(out));
                }
            }
        }
        if (status == ST_OK) {
            printf("%s\n", out);
        } else {
            printf("ERR %s\n", status_code(status));
        }
    }
    jrn_free(&journal);
    return 0;
}
