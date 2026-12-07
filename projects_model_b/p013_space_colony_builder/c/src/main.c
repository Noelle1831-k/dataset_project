#include "common.h"

static void emit_reply(const Reply *reply) {
    if (reply->ok) {
        printf("%s\n", reply->text);
    } else {
        printf("ERR %s\n", reply->code);
    }
}

static bool route(LexLine *lex, Registry *reg, OpsContext *ctx) {
    char command[TOKEN_CAP];
    lex_upper(lex->tokens[0], command, sizeof(command));
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (lex->n == 1) {
            return true;
        }
        printf("ERR ARG\n");
        return false;
    }
    if (!lex_command_known(command)) {
        printf("ERR SYNTAX\n");
        return false;
    }
    if (strcmp(command, "FOUND") == 0) {
        if (lex->n != 3 || !lex_valid_ident(lex->tokens[1])) {
            printf("ERR ARG\n");
        } else {
            char planet[NAME_CAP];
            lex_lower(lex->tokens[2], planet, sizeof(planet));
            Reply reply = ops_found(ctx, lex->tokens[1], planet);
            emit_reply(&reply);
        }
    } else if (strcmp(command, "BUILD") == 0) {
        if (lex->n != 3 || !lex_valid_ident(lex->tokens[1])) {
            printf("ERR ARG\n");
        } else {
            char kind[NAME_CAP];
            lex_lower(lex->tokens[2], kind, sizeof(kind));
            Reply reply = ops_build(ctx, lex->tokens[1], kind);
            emit_reply(&reply);
        }
    } else if (strcmp(command, "ADVANCE") == 0) {
        int64_t ticks = 0;
        bool parsed = lex->n == 3 && lex_integer(lex->tokens[2], 1, 100, &ticks);
        if (!parsed || !lex_valid_ident(lex->tokens[1])) {
            printf("ERR ARG\n");
        } else {
            Reply reply = ops_advance(ctx, lex->tokens[1], ticks);
            emit_reply(&reply);
        }
    } else if (strcmp(command, "DEMOLISH") == 0) {
        if (lex->n != 3 || !lex_valid_ident(lex->tokens[1])) {
            printf("ERR ARG\n");
        } else {
            char kind[NAME_CAP];
            lex_lower(lex->tokens[2], kind, sizeof(kind));
            if (dom_base(kind) == NULL) {
                printf("ERR STRUCTURE\n");
            } else {
                Reply reply = ops_demolish(ctx, lex->tokens[1], kind);
                emit_reply(&reply);
            }
        }
    } else if (strcmp(command, "STATUS") == 0) {
        if (lex->n != 2 || !lex_valid_ident(lex->tokens[1])) {
            printf("ERR ARG\n");
        } else {
            Colony *colony = reg_find(reg, lex->tokens[1]);
            if (colony == NULL) {
                printf("ERR NOT_FOUND\n");
            } else {
                char line[REPLY_CAP];
                met_status_line(colony, line, sizeof(line));
                printf("%s\n", line);
            }
        }
    } else if (strcmp(command, "RANK") == 0) {
        if (lex->n != 1) {
            printf("ERR ARG\n");
        } else {
            Colony *top[5];
            int count = srch_top(reg, top, 5);
            char line[REPLY_CAP];
            met_rank_header(top, count, line, sizeof(line));
            printf("%s\n", line);
            for (int i = 0; i < count; i++) {
                met_rank_entry(i + 1, top[i], line, sizeof(line));
                printf("%s\n", line);
            }
        }
    } else if (strcmp(command, "UNDO") == 0) {
        if (lex->n != 2 || !lex_valid_ident(lex->tokens[1])) {
            printf("ERR ARG\n");
        } else {
            Reply reply = ops_undo(ctx, lex->tokens[1]);
            emit_reply(&reply);
        }
    }
    return false;
}

int main(void) {
    Registry reg;
    Journal journal;
    OpsContext ctx;
    reg_init(&reg);
    jrn_init(&journal);
    ops_init(&ctx, &reg, &journal);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        LexLine lex;
        if (lex_tokenize(line, &lex) != ST_OK) {
            printf("ERR ARG\n");
            continue;
        }
        if (lex.n == 0) {
            continue;
        }
        if (route(&lex, &reg, &ctx)) {
            break;
        }
    }
    return 0;
}
