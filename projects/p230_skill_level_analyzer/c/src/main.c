#include "app.h"

static int execute(int argc, char *tokens[], Store *store, History *journal) {
    if (argc == 0) {
        return 1;
    }
    const char *command = tokens[0];
    if (strcmp(command, "INIT") == 0) {
        if (!require_count(argc, 1)) {
            return 0;
        }
        store_clear(store);
        history_clear(journal);
        printf("OK INIT\n");
        return 1;
    }
    if (strcmp(command, "ADD") == 0) {
        if (!require_count(argc, 6)) {
            return 0;
        }
        Skill skill;
        if (!create_skill(store, journal, tokens, &skill)) {
            return 0;
        }
        int score = difficulty(&skill);
        printf("OK ADD %d %d %s\n", skill.id, score, tier_for(score));
        return 1;
    }
    if (strcmp(command, "UPDATE") == 0) {
        if (!require_count(argc, 5)) {
            return 0;
        }
        Skill old;
        Skill fresh;
        if (!update_skill(store, journal, tokens, &old, &fresh)) {
            return 0;
        }
        int score = difficulty(&fresh);
        printf("OK UPDATE %d %d %s\n", fresh.id, score, tier_for(score));
        return 1;
    }
    if (strcmp(command, "DEL") == 0) {
        if (!require_count(argc, 2)) {
            return 0;
        }
        Skill removed;
        if (!delete_skill(store, journal, tokens, &removed)) {
            return 0;
        }
        printf("OK DEL %d\n", removed.id);
        return 1;
    }
    if (strcmp(command, "EVAL") == 0) {
        if (!require_count(argc, 2)) {
            return 0;
        }
        int skill_id = 0;
        if (!parse_positive(tokens[1], &skill_id)) {
            return 0;
        }
        Skill skill;
        if (!store_get(store, skill_id, &skill)) {
            return fail_with("ERR NOT_FOUND");
        }
        int score = difficulty(&skill);
        printf("EVAL %d %d %s\n", skill_id, score, tier_for(score));
        return 1;
    }
    if (strcmp(command, "STATE") == 0) {
        if (!require_count(argc, 2)) {
            return 0;
        }
        int skill_id = 0;
        if (!parse_positive(tokens[1], &skill_id)) {
            return 0;
        }
        Skill skill;
        if (!store_get(store, skill_id, &skill)) {
            return fail_with("ERR NOT_FOUND");
        }
        int score = difficulty(&skill);
        printf("STATE %d %s %d %d %d %d %s\n", skill_id, skill.name, skill.attr, skill.complexity, skill.progression, score, tier_for(score));
        return 1;
    }
    if (strcmp(command, "QUERY") == 0) {
        if (!require_count(argc, 2)) {
            return 0;
        }
        char wanted[32];
        if (!parse_tier(tokens[1], wanted, sizeof(wanted))) {
            return 0;
        }
        Skill found[MAX_SKILLS];
        int count = 0;
        if (!query_tier(store, wanted, found, MAX_SKILLS, &count)) {
            return 0;
        }
        printf("QUERY %d\n", count);
        for (int index = 0; index < count; index++) {
            int score = difficulty(&found[index]);
            printf("ITEM %d %s %d %s\n", found[index].id, found[index].name, score, tier_for(score));
        }
        return 1;
    }
    if (strcmp(command, "RANK") == 0) {
        if (!require_count(argc, 2)) {
            return 0;
        }
        int limit = 0;
        if (!parse_positive(tokens[1], &limit)) {
            return 0;
        }
        RankRow rows[MAX_SKILLS];
        int count = 0;
        if (!position_rows(store, limit, rows, MAX_SKILLS, &count)) {
            return 0;
        }
        printf("RANK %d\n", count);
        for (int index = 0; index < count; index++) {
            printf("RANK %d %d %s %d %s\n", rows[index].position, rows[index].skill.id, rows[index].skill.name, rows[index].score, rows[index].tier);
        }
        return 1;
    }
    if (strcmp(command, "STATS") == 0) {
        if (!require_count(argc, 1)) {
            return 0;
        }
        Stats values;
        statistics(store, &values);
        printf("STATS %d %d %d %d %d %d %d %d %d %d\n", values.count, values.average, values.minimum, values.maximum, values.median, values.tiers[0], values.tiers[1], values.tiers[2], values.tiers[3], values.tiers[4]);
        return 1;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (!require_count(argc, 1)) {
            return 0;
        }
        char kind[8] = "";
        int skill_id = 0;
        if (!history_undo(journal, store, kind, &skill_id)) {
            return fail_with("ERR EMPTY");
        }
        printf("OK UNDO %s %d\n", kind, skill_id);
        return 1;
    }
    if (strcmp(command, "QUIT") == 0) {
        if (!require_count(argc, 1)) {
            return 0;
        }
        return 2;
    }
    return fail_with("ERR CMD");
}

int main(void) {
    static Store store;
    static History journal;
    static char buffer[MAX_LINE];
    store_clear(&store);
    history_clear(&journal);
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        char *line = trim_line(buffer);
        if (*line == '\0') {
            continue;
        }
        char *tokens[MAX_TOKENS];
        int argc = split_tokens(line, tokens, MAX_TOKENS);
        g_error[0] = '\0';
        int result = execute(argc, tokens, &store, &journal);
        if (result == 0) {
            const char *code = g_error[0] != '\0' ? g_error : "ERR CMD";
            printf("%s\n", code);
        } else if (result == 2) {
            break;
        }
    }
    return 0;
}
