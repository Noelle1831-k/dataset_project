#include "common.h"

typedef struct {
    char terrain[BF_NAME_MAX];
    int64_t supplies;
    int64_t morale;
} InitPacket;

typedef struct {
    char id[ID_MAX];
    char unit[BF_NAME_MAX];
    char stance[BF_NAME_MAX];
    int64_t strength;
    int sector;
} RegisterPacket;

typedef struct {
    char id[ID_MAX];
    bool has_strength;
    bool has_sector;
    bool has_stance;
    int64_t strength;
    int sector;
    char stance[BF_NAME_MAX];
} UpdatePacket;

typedef struct {
    SquadFilter filter;
    char mode[BF_NAME_MAX];
    bool has_top;
    int top;
} FilterPacket;

static bool parse_init(const Lexed *lexed, InitPacket *packet) {
    static const char *const required[] = {"terrain", "supplies", "morale"};
    bool present = false;
    if (!lex_exact(lexed, required, 3, NULL, 0)) return false;
    if (dom_terrain_factor(lex_find(lexed, "terrain")) == 0) return false;
    strncpy(packet->terrain, lex_find(lexed, "terrain"), BF_NAME_MAX - 1);
    if (!lex_optional_int(lexed, "supplies", 0, 1000, &packet->supplies, &present)) return false;
    if (!lex_optional_int(lexed, "morale", 0, 100, &packet->morale, &present)) return false;
    return true;
}

static bool parse_register(const Lexed *lexed, RegisterPacket *packet) {
    static const char *const required[] = {"id", "type", "strength", "sector", "stance"};
    bool present = false;
    if (!lex_exact(lexed, required, 5, NULL, 0)) return false;
    if (!lex_valid_id(lex_find(lexed, "id")) ||
        !dom_valid_unit(lex_find(lexed, "type")) ||
        !dom_valid_stance(lex_find(lexed, "stance"))) return false;
    strncpy(packet->id, lex_find(lexed, "id"), ID_MAX - 1);
    strncpy(packet->unit, lex_find(lexed, "type"), BF_NAME_MAX - 1);
    strncpy(packet->stance, lex_find(lexed, "stance"), BF_NAME_MAX - 1);
    if (!lex_optional_int(lexed, "strength", 1, 1000, &packet->strength, &present)) return false;
    {
        int64_t sector = 0;
        if (!lex_optional_int(lexed, "sector", 1, 9, &sector, &present)) return false;
        packet->sector = (int)sector;
    }
    return true;
}

static bool parse_update(const Lexed *lexed, UpdatePacket *packet) {
    static const char *const required[] = {"id"};
    static const char *const optional[] = {"strength", "sector", "stance"};
    const char *stance;
    if (!lex_exact(lexed, required, 1, optional, 3)) return false;
    if (!lex_valid_id(lex_find(lexed, "id"))) return false;
    strncpy(packet->id, lex_find(lexed, "id"), ID_MAX - 1);
    if (!lex_optional_int(lexed, "strength", 1, 1000, &packet->strength, &packet->has_strength)) {
        return false;
    }
    {
        int64_t sector = 0;
        if (!lex_optional_int(lexed, "sector", 1, 9, &sector, &packet->has_sector)) {
            return false;
        }
        packet->sector = (int)sector;
    }
    stance = lex_find(lexed, "stance");
    if (stance != NULL) {
        if (!dom_valid_stance(stance)) return false;
        packet->has_stance = true;
        strncpy(packet->stance, stance, BF_NAME_MAX - 1);
    }
    return packet->has_strength || packet->has_sector || packet->has_stance;
}

static bool parse_filter(const Lexed *lexed, FilterPacket *packet) {
    static const char *const allowed[] = {"type", "stance", "sector", "min_strength",
                                          "max_strength", "sort", "top"};
    const char *text;
    memset(packet, 0, sizeof(*packet));
    strncpy(packet->mode, "score", BF_NAME_MAX - 1);
    if (!lex_exact(lexed, NULL, 0, allowed, 7)) return false;
    text = lex_find(lexed, "type");
    if (text != NULL) {
        if (!dom_valid_unit(text)) return false;
        packet->filter.has_type = true;
        strncpy(packet->filter.type, text, BF_NAME_MAX - 1);
    }
    text = lex_find(lexed, "stance");
    if (text != NULL) {
        if (!dom_valid_stance(text)) return false;
        packet->filter.has_stance = true;
        strncpy(packet->filter.stance, text, BF_NAME_MAX - 1);
    }
    if (!lex_optional_int(lexed, "sector", 1, 9, &packet->filter.sector,
                          &packet->filter.has_sector)) return false;
    if (!lex_optional_int(lexed, "min_strength", 0, 1000, &packet->filter.min_strength,
                          &packet->filter.has_min)) return false;
    if (!lex_optional_int(lexed, "max_strength", 0, 1000, &packet->filter.max_strength,
                          &packet->filter.has_max)) return false;
    if (packet->filter.has_min && packet->filter.has_max &&
        packet->filter.min_strength > packet->filter.max_strength) return false;
    {
        int64_t top = 0;
        bool has_top = false;
        if (!lex_optional_int(lexed, "top", 1, 50, &top, &has_top)) return false;
        packet->has_top = has_top;
        if (has_top) packet->top = (int)top;
    }
    text = lex_find(lexed, "sort");
    if (text != NULL) {
        if (strcmp(text, "name") != 0 && strcmp(text, "strength") != 0 &&
            strcmp(text, "score") != 0) return false;
        strncpy(packet->mode, text, BF_NAME_MAX - 1);
    }
    return true;
}

static void print_error(StatusCode status) {
    printf("ERR %s\n", status_code(status));
}

static bool handle(OperationEngine *engine, GameState *state, Registry *registry, const char *line) {
    Lexed lexed;
    OpData data;
    if (!lex_line(line, &lexed)) {
        print_error(lexed.status);
        return false;
    }
    if (strcmp(lexed.cmd, "EXIT") == 0 || strcmp(lexed.cmd, "QUIT") == 0) {
        if (lexed.nargs > 0) {
            print_error(ST_BAD_ARG);
            return false;
        }
        return true;
    }
    if (strcmp(lexed.cmd, "INIT") == 0) {
        InitPacket packet;
        if (!parse_init(&lexed, &packet)) {
            print_error(ST_BAD_ARG);
            return false;
        }
        ops_initialize(engine, packet.terrain, packet.supplies, packet.morale);
        printf("OK INIT terrain=%s supplies=%" PRId64 " morale=%" PRId64 "\n",
               packet.terrain, packet.supplies, packet.morale);
        return false;
    }
    if (strcmp(lexed.cmd, "REGISTER") != 0 && strcmp(lexed.cmd, "UPDATE") != 0 &&
        strcmp(lexed.cmd, "ENGAGE") != 0 && strcmp(lexed.cmd, "ROLLBACK") != 0 &&
        strcmp(lexed.cmd, "FILTER") != 0 && strcmp(lexed.cmd, "REPORT") != 0) {
        print_error(ST_UNKNOWN);
        return false;
    }
    if (!state->initialized) {
        print_error(ST_STATE);
        return false;
    }
    if (strcmp(lexed.cmd, "REGISTER") == 0) {
        RegisterPacket packet;
        if (!parse_register(&lexed, &packet)) {
            print_error(ST_BAD_ARG);
            return false;
        }
        data = ops_register(engine, packet.id, packet.unit, packet.strength,
                            packet.sector, packet.stance);
        if (data.status != ST_OK) {
            print_error(data.status);
            return false;
        }
        printf("OK REGISTER id=%s type=%s strength=%" PRId64 " sector=%d stance=%s total=%" PRId64 "\n",
               data.id, data.unit, data.strength, data.sector, data.stance, data.total);
        return false;
    }
    if (strcmp(lexed.cmd, "UPDATE") == 0) {
        UpdatePacket packet;
        memset(&packet, 0, sizeof(packet));
        if (!parse_update(&lexed, &packet)) {
            print_error(ST_BAD_ARG);
            return false;
        }
        data = ops_update(engine, packet.id, packet.has_strength, packet.strength,
                          packet.has_sector, packet.sector, packet.has_stance, packet.stance);
        if (data.status != ST_OK) {
            print_error(data.status);
            return false;
        }
        printf("OK UPDATE id=%s strength=%" PRId64 " sector=%d stance=%s total=%" PRId64 "\n",
               data.id, data.strength, data.sector, data.stance, data.total);
        return false;
    }
    if (strcmp(lexed.cmd, "ENGAGE") == 0) {
        static const char *const required[] = {"sector", "enemy"};
        int64_t sector = 0;
        int64_t enemy = 0;
        bool has_sector = false;
        bool has_enemy = false;
        if (!lex_exact(&lexed, required, 2, NULL, 0) ||
            !lex_optional_int(&lexed, "sector", 1, 9, &sector, &has_sector) ||
            !lex_optional_int(&lexed, "enemy", 1, 1000, &enemy, &has_enemy)) {
            print_error(ST_BAD_ARG);
            return false;
        }
        data = ops_engage(engine, (int)sector, enemy);
        if (data.status != ST_OK) {
            print_error(data.status);
            return false;
        }
        printf("OK ENGAGE sector=%d enemy=%" PRId64 " result=%s force=%" PRId64
               " enemy_power=%" PRId64 " casualties=%" PRId64 " routed=%" PRId64
               " supplies=%" PRId64 " morale=%" PRId64 " battles=%" PRId64 "\n",
               data.sector, data.enemy, data.result, data.force, data.enemy_power,
               data.casualties, data.routed, data.supplies, data.morale, data.battles);
        return false;
    }
    if (strcmp(lexed.cmd, "ROLLBACK") == 0) {
        static const char *const required[] = {"steps"};
        int64_t steps = 0;
        bool has_steps = false;
        if (!lex_exact(&lexed, required, 1, NULL, 0) ||
            !lex_optional_int(&lexed, "steps", 1, 50, &steps, &has_steps)) {
            print_error(ST_BAD_ARG);
            return false;
        }
        data = ops_rollback(engine, (int)steps);
        if (data.status != ST_OK) {
            print_error(data.status);
            return false;
        }
        printf("OK ROLLBACK steps=%" PRId64 " depth=%" PRId64 " total=%" PRId64
               " supplies=%" PRId64 " morale=%" PRId64 "\n",
               data.steps, data.depth, data.total, data.supplies, data.morale);
        return false;
    }
    if (strcmp(lexed.cmd, "FILTER") == 0) {
        FilterPacket packet;
        SquadList all;
        SquadList rows;
        size_t idx;
        if (!parse_filter(&lexed, &packet)) {
            print_error(ST_BAD_ARG);
            return false;
        }
        all = reg_clone(registry);
        rows = srch_query(all.items, all.len, &packet.filter, packet.mode,
                          packet.has_top, packet.top);
        printf("OK FILTER count=%zu\n", rows.len);
        for (idx = 0; idx < rows.len; idx++) {
            char buffer[256];
            met_format_squad(&rows.items[idx], buffer, sizeof(buffer));
            printf("%s\n", buffer);
        }
        squad_list_free(&rows);
        squad_list_free(&all);
        return false;
    }
    if (lexed.nargs > 0) {
        print_error(ST_BAD_ARG);
        return false;
    }
    {
        SquadList all = reg_clone(registry);
        ReportSummary summary = met_evaluate(state, &all);
        char buffer[512];
        met_format_report(&summary, buffer, sizeof(buffer));
        printf("%s\n", buffer);
        squad_list_free(&all);
    }
    return false;
}

int main(void) {
    GameState state;
    Registry registry;
    JournalLog journal;
    OperationEngine engine;
    char line[1024];
    bool stop = false;
    memset(&state, 0, sizeof(state));
    reg_init(&registry);
    jrn_init(&journal);
    ops_init(&engine, &state, &registry, &journal);
    while (!stop && fgets(line, sizeof(line), stdin) != NULL) {
        char *cursor = line;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor++;
        if (*cursor == '\0') continue;
        stop = handle(&engine, &state, &registry, line);
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
