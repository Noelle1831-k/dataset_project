#include "common.h"

typedef struct {
    bool has_owner;
    bool has_tag;
    bool has_min;
    bool has_top;
    char owner[ID_LEN];
    char tag[ID_LEN];
    int64_t min_words;
    int64_t top;
    char sort_key[16];
    char order[16];
} FilterArgs;

static ErrorCode parse_filter_args(const Line *line, FilterArgs *args) {
    memset(args, 0, sizeof(*args));
    snprintf(args->sort_key, sizeof(args->sort_key), "words");
    snprintf(args->order, sizeof(args->order), "desc");
    for (size_t index = 0; index < line->count; ++index) {
        char key[32];
        char value[64];
        ErrorCode status = lex_split_option(line->tokens[index], key, sizeof(key),
                                            value, sizeof(value));
        if (status != ERR_NONE) {
            return status;
        }
        if (strcmp(key, "owner") == 0) {
            if (args->has_owner) {
                return ERR_SYNTAX;
            }
            args->has_owner = true;
            status = lex_parse_identifier(value, args->owner, sizeof(args->owner));
        } else if (strcmp(key, "tag") == 0) {
            if (args->has_tag) {
                return ERR_SYNTAX;
            }
            args->has_tag = true;
            status = lex_parse_identifier(value, args->tag, sizeof(args->tag));
        } else if (strcmp(key, "min_words") == 0) {
            if (args->has_min) {
                return ERR_SYNTAX;
            }
            args->has_min = true;
            status = lex_parse_integer(value, 0, MAX_WORDS, &args->min_words);
        } else if (strcmp(key, "top") == 0) {
            if (args->has_top) {
                return ERR_SYNTAX;
            }
            args->has_top = true;
            status = lex_parse_integer(value, 1, MAX_TOP, &args->top);
        } else if (strcmp(key, "sort") == 0) {
            if (strcmp(value, "words") != 0 && strcmp(value, "id") != 0 &&
                strcmp(value, "version") != 0) {
                return ERR_ARG;
            }
            snprintf(args->sort_key, sizeof(args->sort_key), "%s", value);
            status = ERR_NONE;
        } else if (strcmp(key, "order") == 0) {
            if (strcmp(value, "asc") != 0 && strcmp(value, "desc") != 0) {
                return ERR_ARG;
            }
            snprintf(args->order, sizeof(args->order), "%s", value);
            status = ERR_NONE;
        } else {
            return ERR_SYNTAX;
        }
        if (status != ERR_NONE) {
            return status;
        }
    }
    return ERR_NONE;
}

static ErrorCode run_filter(const Line *line, Registry *registry) {
    FilterArgs args;
    Note *active = NULL;
    Note *rows = NULL;
    size_t active_count = 0;
    size_t row_count = 0;
    char output[512];
    ErrorCode status = parse_filter_args(line, &args);
    if (status != ERR_NONE) {
        return status;
    }
    active = reg_active_copy(registry, &active_count);
    status = srch_filter(active, active_count,
                         args.has_owner ? args.owner : NULL,
                         args.has_tag ? args.tag : NULL, args.has_min,
                         args.min_words, args.sort_key, args.order,
                         args.has_top, args.top, &rows, &row_count);
    free(active);
    if (status != ERR_NONE) {
        return status;
    }
    met_format_filter(row_count, output, sizeof(output));
    puts(output);
    for (size_t index = 0; index < row_count; ++index) {
        met_format_note(&rows[index], output, sizeof(output));
        puts(output);
    }
    free(rows);
    return ERR_NONE;
}

static ErrorCode run_report(const Line *line, Registry *registry,
                            JournalLog *journal) {
    bool has_id = false;
    bool has_top = false;
    char note_id[ID_LEN];
    int64_t top = 0;
    char output[512];
    for (size_t index = 0; index < line->count; ++index) {
        char key[32];
        char value[64];
        ErrorCode status = lex_split_option(line->tokens[index], key, sizeof(key),
                                            value, sizeof(value));
        if (status != ERR_NONE) {
            return status;
        }
        if (strcmp(key, "id") == 0) {
            if (has_id) {
                return ERR_SYNTAX;
            }
            has_id = true;
            status = lex_parse_identifier(value, note_id, sizeof(note_id));
        } else if (strcmp(key, "top") == 0) {
            if (has_top) {
                return ERR_SYNTAX;
            }
            has_top = true;
            status = lex_parse_integer(value, 1, MAX_TOP, &top);
        } else {
            return ERR_SYNTAX;
        }
        if (status != ERR_NONE) {
            return status;
        }
    }
    if (has_id && has_top) {
        return ERR_ARG;
    }
    if (has_id) {
        Note *note = NULL;
        ErrorCode status = reg_lookup(registry, note_id, true, &note);
        if (status != ERR_NONE) {
            return status;
        }
        met_format_note(note, output, sizeof(output));
        puts(output);
        size_t count = 0;
        const Revision *revisions = jrn_revisions(journal, note_id, &count);
        for (size_t index = 0; index < count; ++index) {
            met_format_history(&revisions[index], output, sizeof(output));
            puts(output);
        }
        return ERR_NONE;
    }
    size_t active_count = 0;
    Note *active = reg_active_copy(registry, &active_count);
    size_t row_count = 0;
    OwnerRow *rows = NULL;
    int64_t limit = has_top ? top : 5;
    ErrorCode status = srch_leaderboard(active, active_count, true, limit,
                                        &rows, &row_count);
    if (status == ERR_NONE && !has_top) {
        met_format_stats(active, active_count, registry->deleted, output,
                         sizeof(output));
        puts(output);
    }
    free(active);
    if (status != ERR_NONE) {
        return status;
    }
    for (size_t index = 0; index < row_count; ++index) {
        met_format_rank(&rows[index], index + 1, output, sizeof(output));
        puts(output);
    }
    free(rows);
    return ERR_NONE;
}

static ErrorCode dispatch(const Line *line, Registry *registry,
                          JournalLog *journal) {
    char output[512];
    ErrorCode status;
    if (strcmp(line->command, "CREATE") == 0) {
        char id[ID_LEN];
        char owner[ID_LEN];
        char tag[ID_LEN];
        int64_t words;
        status = lex_arity(line->count, 4);
        if (status != ERR_NONE) return status;
        status = lex_parse_identifier(line->tokens[0], id, sizeof(id));
        if (status != ERR_NONE) return status;
        status = lex_parse_identifier(line->tokens[1], owner, sizeof(owner));
        if (status != ERR_NONE) return status;
        status = lex_parse_integer(line->tokens[2], 0, MAX_WORDS, &words);
        if (status != ERR_NONE) return status;
        status = lex_parse_identifier(line->tokens[3], tag, sizeof(tag));
        if (status != ERR_NONE) return status;
        status = ops_create(registry, journal, id, owner, words, tag, output,
                            sizeof(output));
    } else if (strcmp(line->command, "EDIT") == 0) {
        char id[ID_LEN];
        char actor[ID_LEN];
        int64_t delta;
        status = lex_arity(line->count, 3);
        if (status != ERR_NONE) return status;
        status = lex_parse_identifier(line->tokens[0], id, sizeof(id));
        if (status != ERR_NONE) return status;
        status = lex_parse_integer(line->tokens[1], -MAX_WORDS, MAX_WORDS, &delta);
        if (status != ERR_NONE) return status;
        status = lex_parse_identifier(line->tokens[2], actor, sizeof(actor));
        if (status != ERR_NONE) return status;
        status = ops_edit(registry, journal, id, delta, actor, output,
                          sizeof(output));
    } else if (strcmp(line->command, "SHARE") == 0) {
        char id[ID_LEN];
        char actor[ID_LEN];
        status = lex_arity(line->count, 2);
        if (status != ERR_NONE) return status;
        status = lex_parse_identifier(line->tokens[0], id, sizeof(id));
        if (status != ERR_NONE) return status;
        status = lex_parse_identifier(line->tokens[1], actor, sizeof(actor));
        if (status != ERR_NONE) return status;
        status = ops_share(registry, journal, id, actor, output, sizeof(output));
    } else if (strcmp(line->command, "REMOVE") == 0) {
        char id[ID_LEN];
        status = lex_arity(line->count, 1);
        if (status != ERR_NONE) return status;
        status = lex_parse_identifier(line->tokens[0], id, sizeof(id));
        if (status != ERR_NONE) return status;
        status = ops_remove(registry, journal, id, output, sizeof(output));
    } else if (strcmp(line->command, "RESTORE") == 0) {
        char id[ID_LEN];
        int64_t version;
        status = lex_arity(line->count, 2);
        if (status != ERR_NONE) return status;
        status = lex_parse_identifier(line->tokens[0], id, sizeof(id));
        if (status != ERR_NONE) return status;
        status = lex_parse_integer(line->tokens[1], 1, MAX_WORDS, &version);
        if (status != ERR_NONE) return status;
        status = ops_restore(registry, journal, id, version, output,
                             sizeof(output));
    } else if (strcmp(line->command, "FILTER") == 0) {
        return run_filter(line, registry);
    } else if (strcmp(line->command, "REPORT") == 0) {
        return run_report(line, registry, journal);
    } else {
        return ERR_SYNTAX;
    }
    if (status == ERR_NONE) {
        puts(output);
    }
    return status;
}

int main(void) {
    Registry registry;
    JournalLog journal;
    char raw[8192];
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        Line line;
        int present = lex_tokenize(raw, &line);
        if (present < 0) {
            printf("ERR STATE\n");
            continue;
        }
        if (present == 0) {
            lex_free_line(&line);
            continue;
        }
        if (line.overflow) {
            printf("ERR ARG\n");
            lex_free_line(&line);
            continue;
        }
        if (strcmp(line.command, "EXIT") == 0 ||
            strcmp(line.command, "QUIT") == 0) {
            if (line.count != 0) {
                printf("ERR ARG\n");
                lex_free_line(&line);
                continue;
            }
            lex_free_line(&line);
            break;
        }
        ErrorCode status = dispatch(&line, &registry, &journal);
        if (status != ERR_NONE) {
            printf("ERR %s\n", err_name(status));
        }
        lex_free_line(&line);
    }
    reg_free(&registry);
    jrn_free(&journal);
    return 0;
}
