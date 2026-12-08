#include "common.h"

Team dom_make_team(const char *id, const char *name, int64_t budget) {
    Team team;
    memset(&team, 0, sizeof(team));
    strncpy(team.id, id, TB_MAX_ID);
    strncpy(team.name, name, TB_MAX_ID);
    team.budget = budget;
    return team;
}

Athlete dom_make_athlete(const char *id, const char *team, const char *role,
                         int64_t skill, int64_t stamina, int64_t salary) {
    Athlete athlete;
    memset(&athlete, 0, sizeof(athlete));
    strncpy(athlete.id, id, TB_MAX_ID);
    strncpy(athlete.team, team, TB_MAX_ID);
    strncpy(athlete.role, role, sizeof(athlete.role) - 1);
    athlete.skill = skill;
    athlete.stamina = stamina;
    athlete.salary = salary;
    return athlete;
}

int64_t dom_athlete_score(const Athlete *athlete) {
    return athlete->skill * 3 + athlete->stamina;
}

static int dom_score_compare(const void *left, const void *right) {
    const Athlete *a = (const Athlete *)left;
    const Athlete *b = (const Athlete *)right;
    int64_t score_a = dom_athlete_score(a);
    int64_t score_b = dom_athlete_score(b);
    if (score_a != score_b) {
        return score_a > score_b ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int64_t dom_team_power(const Team *team, const Athlete *roster, int count) {
    Athlete ordered[TB_MAX_ROSTER];
    int copy_count = count;
    if (copy_count > TB_MAX_ROSTER) {
        copy_count = TB_MAX_ROSTER;
    }
    for (int i = 0; i < copy_count; ++i) {
        ordered[i] = roster[i];
    }
    qsort(ordered, (size_t)copy_count, sizeof(Athlete), dom_score_compare);
    int64_t total = (int64_t)team->roster_count * 5;
    int limit = copy_count < 3 ? copy_count : 3;
    for (int i = 0; i < limit; ++i) {
        total += dom_athlete_score(&ordered[i]);
    }
    return total;
}

int64_t dom_total_stamina(const Athlete *roster, int count) {
    int64_t total = 0;
    for (int i = 0; i < count; ++i) {
        total += roster[i].stamina;
    }
    return total;
}

int64_t dom_total_skill(const Athlete *roster, int count) {
    int64_t total = 0;
    for (int i = 0; i < count; ++i) {
        total += roster[i].skill;
    }
    return total;
}

int64_t dom_team_rating(const Athlete *roster, int count) {
    int64_t total = 0;
    for (int i = 0; i < count; ++i) {
        total += roster[i].skill * 2 + roster[i].stamina;
    }
    return total;
}

void dom_apply_drill(Athlete *athlete, const char *drill) {
    if (strcmp(drill, "offense") == 0) {
        athlete->skill += 3;
        athlete->stamina -= 1;
    } else if (strcmp(drill, "defense") == 0) {
        athlete->skill += 1;
        athlete->stamina += 2;
    } else {
        athlete->skill -= 1;
        athlete->stamina += 4;
    }
    if (athlete->skill > TB_MAX_STAT) {
        athlete->skill = TB_MAX_STAT;
    }
    if (athlete->skill < 0) {
        athlete->skill = 0;
    }
    if (athlete->stamina > TB_MAX_STAT) {
        athlete->stamina = TB_MAX_STAT;
    }
    if (athlete->stamina < 0) {
        athlete->stamina = 0;
    }
}

int64_t dom_median(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}
