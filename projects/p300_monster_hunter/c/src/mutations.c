#include "app.h"

void handle_add(World *w, char **tokens, int ntok) {
    long long args[5];
    if (!parse_args(tokens, ntok, 5, args)) {
        print_err("ARGS");
        return;
    }
    long long monster_id = args[0];
    long long zone = args[1];
    long long threat = args[2];
    long long hp = args[3];
    long long reward = args[4];
    if (!in_range(monster_id, 1, MAX_ID)) {
        print_err("RANGE");
        return;
    }
    if (!in_range(zone, 1, 9) || !in_range(threat, 1, 5)) {
        print_err("RANGE");
        return;
    }
    if (!in_range(hp, 1, 100000) || !in_range(reward, 0, MAX_ID)) {
        print_err("RANGE");
        return;
    }
    if (find_monster(w, (int)monster_id) != NULL) {
        print_err("DUP");
        return;
    }
    if (w->count >= w->capacity) {
        print_err("FULL");
        return;
    }

    record_state(w);
    Monster *mon = &w->roster[w->count];
    mon->id = (int)monster_id;
    mon->zone = (int)zone;
    mon->threat = (int)threat;
    mon->hp = (int)hp;
    mon->reward = (int)reward;
    mon->status = STATUS_ACTIVE;
    mon->tracked = 0;
    w->count += 1;
    printf("OK ADD %lld\n", monster_id);
}

void handle_track(World *w, char **tokens, int ntok) {
    long long args[1];
    if (!parse_args(tokens, ntok, 1, args)) {
        print_err("ARGS");
        return;
    }
    Monster *mon = find_monster(w, (int)args[0]);
    if (mon == NULL) {
        print_err("NOT_FOUND");
        return;
    }
    if (mon->status != STATUS_ACTIVE) {
        print_err("STATE");
        return;
    }

    record_state(w);
    mon->tracked += 1;
    w->tracks += 1;
    printf("OK TRACK %lld %d\n", args[0], mon->tracked);
}

void handle_strike(World *w, char **tokens, int ntok) {
    long long args[2];
    if (!parse_args(tokens, ntok, 2, args)) {
        print_err("ARGS");
        return;
    }
    long long monster_id = args[0];
    long long damage = args[1];
    if (!in_range(damage, 1, 100000)) {
        print_err("RANGE");
        return;
    }
    Monster *mon = find_monster(w, (int)monster_id);
    if (mon == NULL) {
        print_err("NOT_FOUND");
        return;
    }
    if (mon->status != STATUS_ACTIVE) {
        print_err("STATE");
        return;
    }

    record_state(w);
    long long applied = damage;
    if (applied > (long long)mon->hp) {
        applied = (long long)mon->hp;
    }
    mon->hp -= (int)applied;
    w->total_damage += applied;

    if (mon->hp <= 0) {
        mon->hp = 0;
        mon->status = STATUS_HUNTED;
        w->hunted += 1;
        long long bounty = (long long)mon->reward + (long long)mon->threat * 100LL;
        w->total_reward += bounty;
        printf("HIT %lld 0 %lld\n", monster_id, bounty);
        return;
    }
    printf("HIT %lld %d 0\n", monster_id, mon->hp);
}

void handle_escape(World *w, char **tokens, int ntok) {
    long long args[1];
    if (!parse_args(tokens, ntok, 1, args)) {
        print_err("ARGS");
        return;
    }
    Monster *mon = find_monster(w, (int)args[0]);
    if (mon == NULL) {
        print_err("NOT_FOUND");
        return;
    }
    if (mon->status != STATUS_ACTIVE) {
        print_err("STATE");
        return;
    }

    record_state(w);
    remove_monster(w, (int)args[0]);
    w->escaped += 1;
    printf("OK ESCAPE %lld\n", args[0]);
}
