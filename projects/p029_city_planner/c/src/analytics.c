#include "app.h"

long long upkeep_of(const Building *b) {
    return (long long)UPKEEP[b->type] * b->level;
}

void unit_outputs(const Building *b, int served, long long *pop, long long *jobs,
                  long long *park, long long *pol) {
    *pop = 0;
    *jobs = 0;
    *park = 0;
    *pol = 0;
    if (b->type == TYPE_RES) {
        *pop = served == 1 ? 8LL * b->level : 2LL * b->level;
    } else if (b->type == TYPE_COM) {
        *jobs = served == 1 ? 5LL * b->level : (long long)b->level;
    } else if (b->type == TYPE_IND) {
        *jobs = served == 1 ? 7LL * b->level : 2LL * b->level;
        *pol = 3LL * b->level;
    } else if (b->type == TYPE_PARK) {
        *park = served == 1 ? 4LL * b->level : (long long)b->level;
    }
}

long long contribution(const Building *b, int served) {
    long long pop = 0;
    long long jobs = 0;
    long long park = 0;
    long long pol = 0;
    unit_outputs(b, served, &pop, &jobs, &park, &pol);
    if (b->type == TYPE_RES) {
        return pop * 3;
    }
    if (b->type == TYPE_COM) {
        return jobs * 4;
    }
    if (b->type == TYPE_IND) {
        return jobs * 4 - pol;
    }
    if (b->type == TYPE_PARK) {
        return park * 5;
    }
    return 1;
}

const char *type_label(int code) {
    if (code < 0 || code >= 5) {
        return "NONE";
    }
    return TYPE_NAMES[code];
}

void compute_metrics(const City *c, const int *dist, Metrics *m) {
    int i = 0;
    long long unemp = 0;
    long long raw = 0;
    memset(m, 0, sizeof(Metrics));
    while (i < c->count) {
        const Building *b = &c->buildings[i];
        int d = building_distance(c, dist, b);
        int served = (d >= 0 && d <= SERVED_RANGE) ? 1 : 0;
        long long pop = 0;
        long long jobs = 0;
        long long park = 0;
        long long pol = 0;
        unit_outputs(b, served, &pop, &jobs, &park, &pol);
        m->pop = m->pop + pop;
        m->jobs = m->jobs + jobs;
        m->park = m->park + park;
        m->pol = m->pol + pol;
        m->upk = m->upk + upkeep_of(b);
        i = i + 1;
    }
    m->emp = m->pop < m->jobs ? m->pop : m->jobs;
    if (m->pop != 0) {
        unemp = (m->pop - m->emp) * 10000 / m->pop;
    }
    raw = 50 + m->park - m->pol - unemp / 200;
    if (raw < 0) {
        m->happy = 0;
    } else if (raw > 100) {
        m->happy = 100;
    } else {
        m->happy = raw;
    }
    m->rev = m->pop * c->tax / 1000;
}

long long city_score(const Metrics *m, long long budget) {
    return m->pop * 3 + m->jobs * 2 + m->happy * 10 + budget / 10;
}

void do_stats(const City *c) {
    int *dist = road_distances(c);
    Metrics m;
    int counts[5] = {0, 0, 0, 0, 0};
    int i = 0;
    compute_metrics(c, dist, &m);
    free(dist);
    while (i < c->count) {
        counts[c->buildings[i].type] = counts[c->buildings[i].type] + 1;
        i = i + 1;
    }
    printf("STATS TICK %d BLD %d RES %d COM %d IND %d PARK %d ROAD %d", c->tick,
           c->count, counts[0], counts[1], counts[2], counts[3], counts[4]);
    printf(" POP %lld JOBS %lld HAP %lld BUDGET %lld TAX %d", m.pop, m.jobs,
           m.happy, c->budget, c->tax);
    printf(" REV %lld UPK %lld SCORE %lld\n", c->total_rev, c->total_upk,
           city_score(&m, c->budget));
}
