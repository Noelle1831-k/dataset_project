#include "common.h"

static Engine g_engine;
static TextBlock g_block;
static LexResult g_lex;
static QuestRow g_quest_rows[MAX_QUESTS];
static MemberRow g_member_rows[MAX_MEMBERS];
static JournalEntry g_history[MAX_SNAPSHOTS];

static void emit_error(const char *code)
{
    printf("ERR %s\n", code);
}

static void emit_operation(const OpResult *out)
{
    int i;
    if (!out->ok) {
        emit_error(out->code);
        return;
    }
    for (i = 0; i < out->line_count; i += 1) {
        printf("%s\n", out->lines[i]);
    }
}

static void emit_block(const TextBlock *block)
{
    int i;
    for (i = 0; i < block->count; i += 1) {
        printf("%s\n", block->lines[i]);
    }
}

static void handle_report(const LexResult *input)
{
    static const char *views[] = {"summary", "quests", "members", "quest", "history"};
    static const char *view_key[] = {"view"};
    static const char *all_optional[] = {
        "status", "role", "min_difficulty", "sort", "limit", "id", "min_points"
    };
    const char *raw_view = lex_arg(input, "view");
    char view[16];
    char role[ROLE_CAP];
    char status[STATUS_CAP];
    char mode[16];
    int64_t number;
    int limit;
    int count;
    int selected;
    int i;
    if (raw_view == NULL || !lex_enum(raw_view, views, 5, view, sizeof(view))) {
        emit_error("BAD_ARG");
        return;
    }
    if (!lex_optional(input, view_key, 1, all_optional, 7)) {
        emit_error("SYNTAX");
        return;
    }
    g_block.count = 0;
    if (strcmp(view, "summary") == 0) {
        static const char *required[] = {"view"};
        if (!lex_exact(input, required, 1)) {
            emit_error("SYNTAX");
            return;
        }
        met_summary(&g_engine, &g_block);
        emit_block(&g_block);
        return;
    }
    if (strcmp(view, "history") == 0) {
        static const char *required[] = {"view"};
        static const char *optional[] = {"limit"};
        if (!lex_optional(input, required, 1, optional, 1)) {
            emit_error("SYNTAX");
            return;
        }
        limit = 0;
        if (lex_arg(input, "limit") != NULL) {
            if (!lex_int(lex_arg(input, "limit"), 1, 80, &number)) {
                emit_error("BAD_ARG");
                return;
            }
            limit = (int)number;
        }
        count = jrn_history(&g_engine.journal, limit, g_history);
        met_history(g_history, count, &g_block);
        emit_block(&g_block);
        return;
    }
    if (strcmp(view, "quest") == 0) {
        static const char *required[] = {"view"};
        static const char *optional[] = {"id"};
        char quest_id[ID_CAP];
        Quest *quest;
        if (!lex_optional(input, required, 1, optional, 1) ||
            lex_arg(input, "id") == NULL) {
            emit_error("SYNTAX");
            return;
        }
        if (!lex_token(lex_arg(input, "id"), 16, quest_id, sizeof(quest_id))) {
            emit_error("BAD_ARG");
            return;
        }
        quest = reg_quest(&g_engine.state, quest_id);
        if (quest == NULL) {
            emit_error("NOT_FOUND");
            return;
        }
        count = reg_quest_rows(&g_engine.state, g_quest_rows);
        for (i = 0; i < count; i += 1) {
            if (strcmp(g_quest_rows[i].id, quest_id) == 0) {
                met_quest_detail(&g_quest_rows[i], &g_block);
                emit_block(&g_block);
                return;
            }
        }
        emit_error("NOT_FOUND");
        return;
    }
    limit = 0;
    if (lex_arg(input, "limit") != NULL) {
        if (!lex_int(lex_arg(input, "limit"), 1, 20, &number)) {
            emit_error("BAD_ARG");
            return;
        }
        limit = (int)number;
    }
    role[0] = '\0';
    if (lex_arg(input, "role") != NULL &&
        !lex_role(lex_arg(input, "role"), role, sizeof(role))) {
        emit_error("BAD_ARG");
        return;
    }
    if (strcmp(view, "quests") == 0) {
        static const char *statuses[] = {"open", "active", "done"};
        static const char *modes[] = {"id", "status", "reward", "progress", "difficulty"};
        int floor = -1;
        status[0] = '\0';
        strcpy(mode, "id");
        if (lex_arg(input, "status") != NULL &&
            !lex_enum(lex_arg(input, "status"), statuses, 3, status, sizeof(status))) {
            emit_error("BAD_ARG");
            return;
        }
        if (lex_arg(input, "min_difficulty") != NULL) {
            if (!lex_int(lex_arg(input, "min_difficulty"), 1, 5, &number)) {
                emit_error("BAD_ARG");
                return;
            }
            floor = (int)number;
        }
        if (lex_arg(input, "sort") != NULL &&
            !lex_enum(lex_arg(input, "sort"), modes, 5, mode, sizeof(mode))) {
            emit_error("BAD_ARG");
            return;
        }
        count = reg_quest_rows(&g_engine.state, g_quest_rows);
        selected = srch_filter_quests(g_quest_rows, count, &g_engine.state,
                                      status, role, floor, g_quest_rows);
        count = selected;
        srch_sort_quests(g_quest_rows, count, mode);
        count = srch_bound(count, limit);
        met_quests(g_quest_rows, count, &g_block);
        emit_block(&g_block);
        return;
    }
    {
        static const char *modes[] = {"id", "points", "completed", "active"};
        int64_t min_points = -1;
        strcpy(mode, "id");
        if (lex_arg(input, "min_points") != NULL) {
            if (!lex_int(lex_arg(input, "min_points"), 0, 100000, &number)) {
                emit_error("BAD_ARG");
                return;
            }
            min_points = number;
        }
        if (lex_arg(input, "sort") != NULL &&
            !lex_enum(lex_arg(input, "sort"), modes, 4, mode, sizeof(mode))) {
            emit_error("BAD_ARG");
            return;
        }
        count = reg_member_rows(&g_engine.state, g_member_rows);
        selected = srch_filter_members(g_member_rows, count, role, min_points,
                                       g_member_rows);
        count = selected;
        srch_sort_members(g_member_rows, count, mode);
        count = srch_bound(count, limit);
        met_members(g_member_rows, count, &g_block);
        emit_block(&g_block);
    }
}

static void execute(const LexResult *input)
{
    static const char *init_keys[] = {"party", "capacity"};
    static const char *register_keys[] = {"member", "name", "role"};
    static const char *quest_keys[] = {"quest", "title", "difficulty", "reward"};
    static const char *assign_keys[] = {"quest", "member"};
    static const char *advance_keys[] = {"quest", "points"};
    static const char *rollback_keys[] = {"steps"};
    OpResult out;
    char first[NAME_CAP];
    char second[NAME_CAP];
    char role[ROLE_CAP];
    int64_t number;
    if (strcmp(input->cmd, "INIT") == 0) {
        if (!lex_exact(input, init_keys, 2)) {
            emit_error("SYNTAX");
            return;
        }
        if (!lex_token(lex_arg(input, "party"), 24, first, sizeof(first))) {
            emit_error("BAD_ARG");
            return;
        }
        if (!lex_int(lex_arg(input, "capacity"), 1, 12, &number)) {
            emit_error("BAD_ARG");
            return;
        }
        ops_init_party(&g_engine, first, (int)number, &out);
        emit_operation(&out);
        return;
    }
    if (strcmp(input->cmd, "REGISTER") == 0) {
        if (!lex_exact(input, register_keys, 3)) {
            emit_error("SYNTAX");
            return;
        }
        if (!lex_token(lex_arg(input, "member"), 16, first, sizeof(first))) {
            emit_error("BAD_ARG");
            return;
        }
        if (!lex_token(lex_arg(input, "name"), 24, second, sizeof(second))) {
            emit_error("BAD_ARG");
            return;
        }
        if (!lex_role(lex_arg(input, "role"), role, sizeof(role))) {
            emit_error("BAD_ARG");
            return;
        }
        ops_register_member(&g_engine, first, second, role, &out);
        emit_operation(&out);
        return;
    }
    if (strcmp(input->cmd, "QUEST") == 0) {
        int difficulty;
        int64_t reward;
        if (!lex_exact(input, quest_keys, 4)) {
            emit_error("SYNTAX");
            return;
        }
        if (!lex_token(lex_arg(input, "quest"), 16, first, sizeof(first))) {
            emit_error("BAD_ARG");
            return;
        }
        if (!lex_token(lex_arg(input, "title"), 24, second, sizeof(second))) {
            emit_error("BAD_ARG");
            return;
        }
        if (!lex_int(lex_arg(input, "difficulty"), 1, 5, &number)) {
            emit_error("BAD_ARG");
            return;
        }
        difficulty = (int)number;
        if (!lex_int(lex_arg(input, "reward"), 10, 500, &reward)) {
            emit_error("BAD_ARG");
            return;
        }
        ops_create_quest(&g_engine, first, second, difficulty, reward, &out);
        emit_operation(&out);
        return;
    }
    if (strcmp(input->cmd, "ASSIGN") == 0) {
        if (!lex_exact(input, assign_keys, 2)) {
            emit_error("SYNTAX");
            return;
        }
        if (!lex_token(lex_arg(input, "quest"), 16, first, sizeof(first)) ||
            !lex_token(lex_arg(input, "member"), 16, second, sizeof(second))) {
            emit_error("BAD_ARG");
            return;
        }
        ops_assign_member(&g_engine, first, second, &out);
        emit_operation(&out);
        return;
    }
    if (strcmp(input->cmd, "ADVANCE") == 0) {
        if (!lex_exact(input, advance_keys, 2)) {
            emit_error("SYNTAX");
            return;
        }
        if (!lex_token(lex_arg(input, "quest"), 16, first, sizeof(first))) {
            emit_error("BAD_ARG");
            return;
        }
        if (!lex_int(lex_arg(input, "points"), 1, 100, &number)) {
            emit_error("BAD_ARG");
            return;
        }
        ops_advance_quest(&g_engine, first, number, &out);
        emit_operation(&out);
        return;
    }
    if (strcmp(input->cmd, "ROLLBACK") == 0) {
        if (!lex_exact(input, rollback_keys, 1)) {
            emit_error("SYNTAX");
            return;
        }
        if (!lex_int(lex_arg(input, "steps"), 1, 8, &number)) {
            emit_error("BAD_ARG");
            return;
        }
        ops_rollback(&g_engine, (int)number, &out);
        emit_operation(&out);
        return;
    }
    if (strcmp(input->cmd, "REPORT") == 0) {
        handle_report(input);
        return;
    }
    emit_error("UNKNOWN_CMD");
}

int main(void)
{
    char line[512];
    ops_init(&g_engine);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        LexStatus status = lex_split(line, &g_lex);
        if (status == LEX_EMPTY) {
            continue;
        }
        if (status == LEX_SYNTAX) {
            emit_error("SYNTAX");
            continue;
        }
        if (strcmp(g_lex.cmd, "EXIT") == 0 || strcmp(g_lex.cmd, "QUIT") == 0) {
            if (g_lex.nargs > 0) {
                emit_error("SYNTAX");
                continue;
            }
            printf("BYE\n");
            return 0;
        }
        execute(&g_lex);
    }
    return 0;
}
