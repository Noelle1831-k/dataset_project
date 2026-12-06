#include "app.h"

static int queryKnown(const char *sub) {
    if (strcmp(sub, "targets") == 0 || strcmp(sub, "reach") == 0) {
        return 1;
    }
    if (strcmp(sub, "dead") == 0 || strcmp(sub, "pos") == 0 || strcmp(sub, "tiles") == 0) {
        return 1;
    }
    return 0;
}

static void dispatch(Mission *m, Journal *j, const Command *cmd) {
    MutResult res;
    char verb[MAX_VERB_LEN];
    char buf[256];
    char sub[MAX_ARG_LEN];
    int pos;
    int pri;
    int armor;
    int steps;
    int limit;
    int i;
    if (strcmp(cmd->verb, "SPAWN") == 0) {
        if (!argCount(cmd, 4)) {
            printf("ERR ARGS\n");
            return;
        }
        if (!validId(cmd->args[0])) {
            printf("ERR ARGS\n");
            return;
        }
        if (!boundedInt(cmd->args[1], 0, MAX_TILES, &pos) ||
            !boundedInt(cmd->args[2], 1, MAX_PRI, &pri) ||
            !boundedInt(cmd->args[3], 0, MAX_ARMOR, &armor)) {
            printf("ERR RANGE\n");
            return;
        }
        recordFrame(j, m, "SPAWN");
        res = spawnTarget(m, cmd->args[0], pos, pri, armor);
        if (!res.ok) {
            discardFrame(j);
            printf("%s\n", res.err);
            return;
        }
        printf("%s\n", res.line);
        return;
    }
    if (strcmp(cmd->verb, "MOVE") == 0 || strcmp(cmd->verb, "SNEAK") == 0) {
        if (!argCount(cmd, 1)) {
            printf("ERR ARGS\n");
            return;
        }
        if (!boundedInt(cmd->args[0], -MAX_STEPS, MAX_STEPS, &steps)) {
            printf("ERR RANGE\n");
            return;
        }
        recordFrame(j, m, cmd->verb);
        res = advanceMission(m, steps, strcmp(cmd->verb, "SNEAK") == 0);
        if (!res.ok) {
            discardFrame(j);
            printf("%s\n", res.err);
            return;
        }
        printf("%s\n", res.line);
        return;
    }
    if (strcmp(cmd->verb, "STRIKE") == 0) {
        if (!argCount(cmd, 1)) {
            printf("ERR ARGS\n");
            return;
        }
        if (!validId(cmd->args[0])) {
            printf("ERR ARGS\n");
            return;
        }
        recordFrame(j, m, "STRIKE");
        res = strikeTarget(m, cmd->args[0]);
        if (!res.ok) {
            discardFrame(j);
            printf("%s\n", res.err);
            return;
        }
        printf("%s\n", res.line);
        return;
    }
    if (strcmp(cmd->verb, "UNDO") == 0) {
        int alive = 0;
        if (!argCount(cmd, 0)) {
            printf("ERR ARGS\n");
            return;
        }
        if (!rollback(j, m, verb)) {
            printf("ERR NO_UNDO\n");
            return;
        }
        for (i = 0; i < m->count; i += 1) {
            if (m->targets[i].alive) {
                alive += 1;
            }
        }
        snprintf(buf, sizeof(buf), "OK UNDO cmd=%s pos=%d energy=%d score=%d targets=%d",
                 verb, m->pos, m->energy, m->score, alive);
        printf("%s\n", buf);
        return;
    }
    if (strcmp(cmd->verb, "QUERY") == 0) {
        if (!argCount(cmd, 1)) {
            printf("ERR ARGS\n");
            return;
        }
        snprintf(sub, sizeof(sub), "%s", cmd->args[0]);
        for (i = 0; sub[i] != '\0'; i += 1) {
            if (sub[i] >= 'A' && sub[i] <= 'Z') {
                sub[i] = (char)(sub[i] - 'A' + 'a');
            }
        }
        if (!queryKnown(sub)) {
            printf("ERR BAD_QUERY\n");
            return;
        }
        printf("OK QUERY %s ", sub);
        dispatchQuery(m, sub);
        return;
    }
    if (strcmp(cmd->verb, "RANK") == 0) {
        if (!argCount(cmd, 1)) {
            printf("ERR ARGS\n");
            return;
        }
        if (!boundedInt(cmd->args[0], 1, 1000, &limit)) {
            printf("ERR RANGE\n");
            return;
        }
        printf("OK RANK ");
        rankLines(m, limit);
        return;
    }
    if (strcmp(cmd->verb, "STATS") == 0) {
        if (!argCount(cmd, 0)) {
            printf("ERR ARGS\n");
            return;
        }
        statsLine(m, buf, sizeof(buf));
        printf("%s\n", buf);
        return;
    }
    if (strcmp(cmd->verb, "STATE") == 0) {
        if (!argCount(cmd, 0)) {
            printf("ERR ARGS\n");
            return;
        }
        stateLine(m, buf, sizeof(buf));
        printf("%s\n", buf);
        return;
    }
    if (strcmp(cmd->verb, "HISTORY") == 0) {
        if (!argCount(cmd, 0)) {
            printf("ERR ARGS\n");
            return;
        }
        printf("OK HISTORY depth=%d cap=%d\n", j->count, MAX_HISTORY);
        return;
    }
    if (strcmp(cmd->verb, "BEST") == 0) {
        if (!argCount(cmd, 0)) {
            printf("ERR ARGS\n");
            return;
        }
        rankSummary(m, buf, sizeof(buf));
        printf("%s\n", buf);
        return;
    }
    printf("ERR UNKNOWN\n");
}

int main(void) {
    Mission mission;
    Journal journal;
    Command cmd;
    char line[LINE_BUF];
    int active = 0;
    int tiles;
    int energy;
    missionInit(&mission, 1, 1);
    journalInit(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (!parseCmd(line, &cmd)) {
            continue;
        }
        if (strcmp(cmd.verb, "QUIT") == 0) {
            printf("BYE\n");
            break;
        }
        if (strcmp(cmd.verb, "INIT") == 0) {
            if (!argCount(&cmd, 2)) {
                printf("ERR ARGS\n");
                continue;
            }
            if (!boundedInt(cmd.args[0], 1, MAX_TILES, &tiles) ||
                !boundedInt(cmd.args[1], 1, MAX_ENERGY, &energy)) {
                printf("ERR RANGE\n");
                continue;
            }
            missionFree(&mission);
            missionInit(&mission, tiles, energy);
            journalFree(&journal);
            journalInit(&journal);
            active = 1;
            printf("OK INIT tiles=%d energy=%d\n", tiles, energy);
            continue;
        }
        if (!active) {
            printf("ERR NO_INIT\n");
            continue;
        }
        dispatch(&mission, &journal, &cmd);
    }
    missionFree(&mission);
    journalFree(&journal);
    return 0;
}
