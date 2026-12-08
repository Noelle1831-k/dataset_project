#include "common.h"

static const char *const INIT_KEYS[] = {"zones"};
static const char *const DEPLOY_KEYS[] = {"side", "cls", "str", "morale", "zone"};
static const char *const MOVE_KEYS[] = {"id", "zone"};
static const char *const STRIKE_KEYS[] = {"atk", "def"};
static const char *const REPORT_KEYS[] = {"id", "side", "zone", "top"};

static CommandId parse_command(const char *text) {
    static const struct {
        const char *name;
        CommandId id;
    } table[] = {
        {"INIT", CMD_INIT},
        {"DEPLOY", CMD_DEPLOY},
        {"MOVE", CMD_MOVE},
        {"STRIKE", CMD_STRIKE},
        {"ADVANCE", CMD_ADVANCE},
        {"UNDO", CMD_UNDO},
        {"REPORT", CMD_REPORT},
        {"EXIT", CMD_EXIT},
        {"QUIT", CMD_EXIT},
    };
    size_t count = sizeof(table) / sizeof(table[0]);
    for (size_t i = 0; i < count; i++) {
        if (strcmp(table[i].name, text) == 0) {
            return table[i].id;
        }
    }
    return CMD_NONE;
}

static void make_upper(const char *source, char *target, size_t cap) {
    size_t i = 0;
    while (source[i] != '\0' && i + 1 < cap) {
        char ch = source[i];
        target[i] = (ch >= 'a' && ch <= 'z') ? (char)(ch - 'a' + 'A') : ch;
        i++;
    }
    target[i] = '\0';
}

static ErrorCode run_report(Board *board, char tokens[][MAX_TOKEN_LEN + 1], int count,
                            LineBuf *out) {
    if (!reg_initialized(board)) {
        return ERR_STATE;
    }
    if (count == 0) {
        met_digest(board, out);
        return ERR_NONE;
    }
    FieldList fields;
    ErrorCode err = lex_fields(tokens, count, REPORT_KEYS, 4, &fields);
    if (err != ERR_NONE) {
        return err;
    }
    const char *id = lex_field(&fields, "id");
    const char *side_text = lex_field(&fields, "side");
    const char *zone_text = lex_field(&fields, "zone");
    const char *top_text = lex_field(&fields, "top");
    int side = -1;
    int zone = 0;
    int limit = -1;
    if (side_text != NULL) {
        side = dom_side_from_text(side_text, &err);
        if (err != ERR_NONE) {
            return err;
        }
    }
    if (zone_text != NULL) {
        zone = (int)lex_int(zone_text, 1, board->zones, &err);
        if (err != ERR_NONE) {
            return err;
        }
    }
    if (top_text != NULL) {
        limit = (int)lex_int(top_text, 1, MAX_UNITS, &err);
        if (err != ERR_NONE) {
            return err;
        }
    }
    if (id != NULL) {
        Unit *unit = NULL;
        err = reg_require(board, id, &unit);
        if (err != ERR_NONE) {
            return err;
        }
    }
    Unit rows[MAX_UNITS];
    int matched = srch_filter(board, side, zone, id, rows, MAX_UNITS);
    matched = srch_topk(rows, matched, limit);
    met_render_units(rows, matched, out);
    return ERR_NONE;
}

static ErrorCode dispatch(OpsContext *ctx, CommandId cmd, char tokens[][MAX_TOKEN_LEN + 1],
                          int count, LineBuf *out) {
    FieldList fields;
    ErrorCode err = ERR_SYNTAX;
    switch (cmd) {
        case CMD_INIT:
            err = lex_fields(tokens + 1, count - 1, INIT_KEYS, 1, &fields);
            return err == ERR_NONE ? ops_init(ctx, &fields, out) : err;
        case CMD_DEPLOY:
            err = lex_fields(tokens + 1, count - 1, DEPLOY_KEYS, 5, &fields);
            return err == ERR_NONE ? ops_deploy(ctx, &fields, out) : err;
        case CMD_MOVE:
            err = lex_fields(tokens + 1, count - 1, MOVE_KEYS, 2, &fields);
            return err == ERR_NONE ? ops_move(ctx, &fields, out) : err;
        case CMD_STRIKE:
            err = lex_fields(tokens + 1, count - 1, STRIKE_KEYS, 2, &fields);
            return err == ERR_NONE ? ops_strike(ctx, &fields, out) : err;
        case CMD_ADVANCE:
            err = lex_fields(tokens + 1, count - 1, NULL, 0, &fields);
            return err == ERR_NONE ? ops_advance(ctx, &fields, out) : err;
        case CMD_UNDO:
            err = lex_fields(tokens + 1, count - 1, NULL, 0, &fields);
            return err == ERR_NONE ? ops_undo(ctx, &fields, out) : err;
        case CMD_REPORT:
            return run_report(ctx->board, tokens + 1, count - 1, out);
        default:
            return ERR_SYNTAX;
    }
}

int main(void) {
    Board board;
    Journal journal;
    OpsContext ctx;
    memset(&board, 0, sizeof(board));
    jrn_clear(&journal);
    ctx.board = &board;
    ctx.journal = &journal;
    char line[512];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][MAX_TOKEN_LEN + 1];
        int count = lex_split(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (count < 0) {
            printf("ERR SYNTAX\n");
            continue;
        }
        char head[MAX_TOKEN_LEN + 1];
        make_upper(tokens[0], head, sizeof(head));
        CommandId cmd = parse_command(head);
        if (cmd == CMD_EXIT) {
            if (count > 1) {
                printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        LineBuf batch;
        batch.count = 0;
        ErrorCode err = dispatch(&ctx, cmd, tokens, count, &batch);
        if (err != ERR_NONE) {
            printf("ERR %s\n", err_name(err));
            continue;
        }
        for (int i = 0; i < batch.count; i++) {
            printf("%s\n", batch.items[i]);
        }
    }
    return 0;
}
