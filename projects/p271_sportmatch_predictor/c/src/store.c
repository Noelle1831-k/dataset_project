#include "app.h"

static void copy_id(char *dst, const char *src) {
    snprintf(dst, ID_LEN, "%s", src);
}

void store_init(Store *store) {
    store->team_count = 0;
    store->fixture_count = 0;
    store->seq = 0;
}

Team make_team(const char *sport, long long wins, long long draws, long long losses, long long gf, long long ga) {
    Team team;
    memset(&team, 0, sizeof(team));
    copy_id(team.sport, sport);
    team.w = wins;
    team.d = draws;
    team.l = losses;
    team.gf = gf;
    team.ga = ga;
    return team;
}

Fixture make_fixture(const char *fid, const char *home, const char *away, const char *sport, long long seq) {
    Fixture fixture;
    memset(&fixture, 0, sizeof(fixture));
    copy_id(fixture.fid, fid);
    copy_id(fixture.home, home);
    copy_id(fixture.away, away);
    copy_id(fixture.sport, sport);
    fixture.seq = seq;
    fixture.has_pred = false;
    fixture.evaluated = false;
    return fixture;
}

int find_team(const Store *store, const char *tid) {
    for (int i = 0; i < store->team_count; i += 1) {
        if (strcmp(store->teams[i].tid, tid) == 0) {
            return i;
        }
    }
    return -1;
}

int find_fixture(const Store *store, const char *fid) {
    for (int i = 0; i < store->fixture_count; i += 1) {
        if (strcmp(store->fixtures[i].fid, fid) == 0) {
            return i;
        }
    }
    return -1;
}

bool team_exists(const Store *store, const char *tid) {
    return find_team(store, tid) >= 0;
}

bool fixture_exists(const Store *store, const char *fid) {
    return find_fixture(store, fid) >= 0;
}

Team snapshot_team(const Store *store, const char *tid) {
    int idx = find_team(store, tid);
    if (idx < 0) {
        Team empty;
        memset(&empty, 0, sizeof(empty));
        return empty;
    }
    return store->teams[idx];
}

void remove_team(Store *store, const char *tid) {
    int idx = find_team(store, tid);
    if (idx < 0) {
        return;
    }
    for (int i = idx; i + 1 < store->team_count; i += 1) {
        store->teams[i] = store->teams[i + 1];
    }
    store->team_count -= 1;
}

void remove_fixture(Store *store, const char *fid) {
    int idx = find_fixture(store, fid);
    if (idx < 0) {
        return;
    }
    for (int i = idx; i + 1 < store->fixture_count; i += 1) {
        store->fixtures[i] = store->fixtures[i + 1];
    }
    store->fixture_count -= 1;
}

void clear_prediction(Store *store, const char *fid) {
    int idx = find_fixture(store, fid);
    if (idx < 0) {
        return;
    }
    Fixture *fixture = &store->fixtures[idx];
    fixture->has_pred = false;
    fixture->ph = 0;
    fixture->pd = 0;
    fixture->pa = 0;
    fixture->pick[0] = '\0';
}

void clear_evaluation(Store *store, const char *fid) {
    int idx = find_fixture(store, fid);
    if (idx < 0) {
        return;
    }
    Fixture *fixture = &store->fixtures[idx];
    fixture->evaluated = false;
    fixture->actual[0] = '\0';
    fixture->skill = 0;
}

int fixture_order(const Store *store, int *out) {
    int count = 0;
    for (int i = 0; i < store->fixture_count; i += 1) {
        out[count] = i;
        count += 1;
    }
    return count;
}
