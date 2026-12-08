#include "common.h"

static const char *status_name(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_SYNTAX: return "SYNTAX";
        case ST_BOUNDS: return "BOUNDS";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_STATE: return "STATE";
        case ST_POLICY: return "POLICY";
        case ST_TARGET: return "TARGET";
        default: return "UNKNOWN";
    }
}

static void lowercase(char *text) { for (; *text; ++text) *text = (char)tolower((unsigned char)*text); }

static StatusCode dispatch(Engine *engine, Lexed *line, Output *out, bool *stop) {
    static const char *init_keys[] = {"teama", "teamb"};
    static const char *register_keys[] = {"id", "side", "role", "hp", "atk", "def", "spd"};
    static const char *act_keys[] = {"actor", "target", "skill"};
    static const char *report_keys[] = {"side", "role", "sort", "top"};
    char text[LINE_LEN];
    *stop = false;
    if (strcmp(line->command, "EXIT") == 0 || strcmp(line->command, "QUIT") == 0) {
        if (line->count != 0) return ST_BAD_ARG;
        out_add(out, "OK BYE");
        *stop = true;
        return ST_OK;
    }
    if (strcmp(line->command, "INIT") == 0) {
        StatusCode status = lex_allow(line, init_keys, 2);
        if (status != ST_OK) return status;
        const char *first = lex_get(line, "teama");
        const char *second = lex_get(line, "teamb");
        if (first == NULL) first = "BLUE";
        if (second == NULL) second = "RED";
        if (!dom_valid_id(first) || !dom_valid_id(second)) return ST_BAD_ARG;
        status = ops_init(engine, first, second, text, sizeof(text));
        if (status == ST_OK) out_add(out, text);
        return status;
    }
    if (strcmp(line->command, "REGISTER") == 0) {
        StatusCode status = lex_require(line, register_keys, 7);
        if (status != ST_OK) return status;
        const char *uid = lex_get(line, "id");
        const char *side_text = lex_get(line, "side");
        const char *role = lex_get(line, "role");
        if (!dom_valid_id(uid) || strlen(side_text) != 1 || !dom_known_role(role)) return ST_BAD_ARG;
        char side = (char)toupper((unsigned char)side_text[0]);
        if (side != 'A' && side != 'B') return ST_BAD_ARG;
        int64_t hp, atk, defense, spd;
        if ((status = lex_int(lex_get(line, "hp"), 1, 9999, &hp)) != ST_OK) return status;
        if ((status = lex_int(lex_get(line, "atk"), 1, 999, &atk)) != ST_OK) return status;
        if ((status = lex_int(lex_get(line, "def"), 0, 999, &defense)) != ST_OK) return status;
        if ((status = lex_int(lex_get(line, "spd"), 1, 999, &spd)) != ST_OK) return status;
        status = ops_register(engine, uid, side, role, hp, atk, defense, spd, text, sizeof(text));
        if (status == ST_OK) out_add(out, text);
        return status;
    }
    if (strcmp(line->command, "ACT") == 0) {
        StatusCode status = lex_require(line, act_keys, 3);
        if (status != ST_OK) return status;
        const char *actor = lex_get(line, "actor");
        const char *target = lex_get(line, "target");
        const char *skill = lex_get(line, "skill");
        if (!dom_valid_id(actor) || !dom_valid_id(target) || !dom_known_skill(skill)) return ST_BAD_ARG;
        status = ops_act(engine, actor, target, skill, text, sizeof(text));
        if (status == ST_OK) out_add(out, text);
        return status;
    }
    if (strcmp(line->command, "UNDO") == 0) {
        if (line->count != 0) return ST_BAD_ARG;
        StatusCode undo_status = ops_undo(engine, text, sizeof(text));
        if (undo_status == ST_OK) out_add(out, text);
        return undo_status;
    }
    if (strcmp(line->command, "STATE") == 0) {
        if (line->count != 0) return ST_BAD_ARG;
        ops_status(engine, out);
        return ops_units(engine, out);
    }
    if (strcmp(line->command, "REPORT") == 0) {
        StatusCode status = lex_allow(line, report_keys, 4);
        if (status != ST_OK) return status;
        const char *side_text = lex_get(line, "side");
        const char *role_text = lex_get(line, "role");
        const char *field_text = lex_get(line, "sort");
        const char *top_text = lex_get(line, "top");
        char side = '\0', role[16] = "", field[16] = "hp";
        if (side_text != NULL) {
            if (strlen(side_text) != 1) return ST_BAD_ARG;
            side = (char)toupper((unsigned char)side_text[0]);
            if (side != 'A' && side != 'B') return ST_BAD_ARG;
        }
        if (role_text != NULL) { snprintf(role, sizeof(role), "%s", role_text); lowercase(role); if (!dom_known_role(role)) return ST_BAD_ARG; }
        if (field_text != NULL) { snprintf(field, sizeof(field), "%s", field_text); lowercase(field); }
        if (strcmp(field, "hp") != 0 && strcmp(field, "atk") != 0 && strcmp(field, "def") != 0 && strcmp(field, "spd") != 0 && strcmp(field, "energy") != 0) return ST_BAD_ARG;
        int64_t top = 20;
        if (top_text != NULL && (status = lex_int(top_text, 1, 20, &top)) != ST_OK) return status;
        Unit pool[MAX_UNITS], selected[MAX_UNITS];
        int count = 0, selected_count = 0;
        reg_all(&engine->registry, pool, &count);
        srch_filter(pool, count, side, role, selected, &selected_count);
        return met_report(selected, selected_count, field, (int)top, out);
    }
    return ST_UNKNOWN;
}

int main(void) {
    Engine engine;
    memset(&engine, 0, sizeof(engine));
    char raw[LINE_LEN];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        TokenList tokens;
        if (lex_tokenize(raw, &tokens) != ST_OK || tokens.count == 0) {
            if (tokens.count != 0) printf("ERR SYNTAX\n");
            continue;
        }
        Lexed line;
        Output result;
        result.count = 0;
        StatusCode status = lex_decode(&tokens, &line);
        bool stop = false;
        if (status == ST_OK) status = dispatch(&engine, &line, &result, &stop);
        if (status != ST_OK) {
            printf("ERR %s\n", status_name(status));
            continue;
        }
        for (int i = 0; i < result.count; ++i) printf("%s\n", result.lines[i]);
        if (stop) break;
    }
    return 0;
}
