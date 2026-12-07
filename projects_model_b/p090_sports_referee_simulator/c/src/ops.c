#include "common.h"

void ops_init(OpsEngine *ops, RegIndex *reg, JrLog *journal) {
    memset(ops, 0, sizeof(*ops));
    ops->registry = reg;
    ops->journal = journal;
    ops->hasMatch = false;
}

bool ops_init_match(OpsEngine *ops, const char *home, const char *away,
                    const char *mode, const char **code) {
    DomMatch fresh;
    if (ops->hasMatch) {
        *code = "DUP";
        return false;
    }
    if (!dom_build(home, away, mode, &fresh)) {
        *code = "ARG";
        return false;
    }
    ops->match = fresh;
    ops->hasMatch = true;
    reg_bind(ops->registry, &ops->match);
    jrn_record(ops->journal, "INIT", NULL, &ops->match, 0);
    printf("OK INIT %s %s %s\n", home, away, mode);
    return true;
}

bool ops_step(OpsEngine *ops, int64_t count, const char **code) {
    int64_t incidents;
    int64_t baseTick;
    int64_t offset;
    JrSnapshot snap;
    if (!ops->hasMatch) {
        *code = "STATE";
        return false;
    }
    incidents = count * dom_mode_weight(ops->match.mode);
    dom_snapshot(&ops->match, &snap);
    jrn_push(ops->journal, &snap, "STEP");
    baseTick = ops->match.tick;
    ops->match.tick = baseTick + count;
    for (offset = 0; offset < incidents; offset++) {
        DomTeam *team;
        if ((baseTick + offset) % 2 == 0) {
            team = dom_home(&ops->match);
        } else {
            team = dom_away(&ops->match);
        }
        team->discipline += 20;
        dom_clamp(team);
    }
    jrn_record(ops->journal, "STEP", NULL, &ops->match, incidents);
    printf("OK STEP %" PRId64 " %" PRId64 "\n", ops->match.tick, incidents);
    return true;
}

bool ops_flag(OpsEngine *ops, const char *ident, const char *kind, const char **code) {
    DomTeam *team;
    JrSnapshot snap;
    int64_t penalty = 0;
    int64_t before;
    int64_t escalated = 0;
    if (!ops->hasMatch) {
        *code = "STATE";
        return false;
    }
    team = reg_lookup(ops->registry, ident);
    if (team == NULL) {
        *code = "NOTFOUND";
        return false;
    }
    if (!dom_penalty(kind, ops->match.mode, &penalty)) {
        *code = "ARG";
        return false;
    }
    dom_snapshot(&ops->match, &snap);
    jrn_push(ops->journal, &snap, "FLAG");
    before = team->discipline;
    team->discipline += penalty;
    dom_clamp(team);
    ops->match.flags++;
    if (strcmp(kind, "FOUL") == 0) {
        team->fouls++;
        ops->match.fouls++;
    } else if (strcmp(kind, "OFFSIDE") == 0) {
        team->offsides++;
    } else if (strcmp(kind, "TIME") == 0) {
        team->times++;
    } else if (strcmp(kind, "CARD") == 0) {
        team->cards++;
        ops->match.cards++;
        if (team->cards % 3 == 0) {
            team->discipline += 900;
            dom_clamp(team);
            escalated = 1;
        }
    } else if (strcmp(kind, "GOAL") == 0) {
        team->goals++;
        ops->match.goals++;
    }
    if (before < 5000 && team->discipline >= 5000) {
        ops->match.alerts++;
        escalated = 1;
    }
    jrn_record(ops->journal, "FLAG", ident, &ops->match, penalty);
    printf("OK FLAG %s %s disc=%" PRId64 " cards=%" PRId64 " goals=%" PRId64 " esc=%" PRId64 "\n",
           ident, kind, team->discipline, team->cards, team->goals, escalated);
    return true;
}

bool ops_undo(OpsEngine *ops, const char **code) {
    JrSnapshot snap;
    if (!ops->hasMatch) {
        *code = "STATE";
        return false;
    }
    if (!jrn_pop(ops->journal, &snap)) {
        *code = "EMPTY";
        return false;
    }
    dom_restore(&ops->match, &snap);
    jrn_record(ops->journal, "UNDO", NULL, &ops->match, 0);
    printf("OK UNDO %" PRId64 "\n", ops->match.tick);
    return true;
}

bool ops_state(const OpsEngine *ops, const char **code) {
    const DomTeam *home;
    const DomTeam *away;
    if (!ops->hasMatch) {
        *code = "STATE";
        return false;
    }
    home = reg_lookup(ops->registry, ops->match.home);
    away = reg_lookup(ops->registry, ops->match.away);
    if (home == NULL || away == NULL) {
        *code = "STATE";
        return false;
    }
    printf("STATE tick=%" PRId64 " mode=%s %s=%" PRId64 "/%" PRId64 " %s=%" PRId64 "/%" PRId64 "\n",
           ops->match.tick, ops->match.mode,
           ops->match.home, home->goals, home->discipline,
           ops->match.away, away->goals, away->discipline);
    return true;
}
