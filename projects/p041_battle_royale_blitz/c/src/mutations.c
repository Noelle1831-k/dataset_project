#include "app.h"

static const int ZONE_TICK_DAMAGE = 5;
static const int ZONE_SHRINK_DAMAGE = 7;

void do_spawn(Arena *a, char tokens[][TOKEN_LEN], int ntok) {
    char pid[MAX_ID];
    char squad[MAX_ID];
    int x = 0;
    int y = 0;
    int hp = 0;
    if (ntok != 6) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!parse_id(tokens[1], pid) || !parse_id(tokens[5], squad)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!parse_int(tokens[2], &x) || !parse_int(tokens[3], &y) ||
        !parse_int(tokens[4], &hp)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (a == NULL) {
        printf("ERR NO_INIT\n");
        return;
    }
    if (find_player(a, pid) != NULL) {
        printf("ERR DUP_ID\n");
        return;
    }
    if (!in_bounds(a, x, y)) {
        printf("ERR RANGE\n");
        return;
    }
    if (hp < 1 || hp > 100) {
        printf("ERR RANGE\n");
        return;
    }
    record_state(a);
    player_init(&a->players[a->count], pid, x, y, hp, squad);
    a->count += 1;
    printf("OK SPAWN %s\n", pid);
}

void do_loot(Arena *a, char tokens[][TOKEN_LEN], int ntok) {
    char pid[MAX_ID];
    char kind[16];
    int tier = 0;
    int i = 0;
    int limit = 0;
    Player *p = NULL;
    if (ntok != 4) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!parse_id(tokens[1], pid) || !parse_int(tokens[3], &tier)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    while (tokens[2][i] != '\0' && i < 15) {
        char ch = tokens[2][i];
        if (ch >= 'A' && ch <= 'Z') {
            ch = (char)(ch + 32);
        }
        kind[i] = ch;
        i += 1;
    }
    kind[i] = '\0';
    if (strcmp(kind, "weapon") != 0 && strcmp(kind, "vest") != 0) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    limit = strcmp(kind, "weapon") == 0 ? 3 : 2;
    if (tier < 0 || tier > limit) {
        printf("ERR RANGE\n");
        return;
    }
    if (a == NULL) {
        printf("ERR NO_INIT\n");
        return;
    }
    p = find_player(a, pid);
    if (p == NULL) {
        printf("ERR NO_PLAYER\n");
        return;
    }
    int cur = strcmp(kind, "weapon") == 0 ? p->weapon : p->vest;
    if (tier <= cur) {
        printf("OK LOOT %s %d\n", pid, cur);
        return;
    }
    record_state(a);
    if (strcmp(kind, "weapon") == 0) {
        p->weapon = tier;
    } else {
        p->vest = tier;
    }
    printf("OK LOOT %s %d\n", pid, tier);
}

void do_move(Arena *a, char tokens[][TOKEN_LEN], int ntok) {
    char pid[MAX_ID];
    int dx = 0;
    int dy = 0;
    Player *p = NULL;
    if (ntok != 4) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!parse_id(tokens[1], pid) || !parse_int(tokens[2], &dx) ||
        !parse_int(tokens[3], &dy)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (a == NULL) {
        printf("ERR NO_INIT\n");
        return;
    }
    p = find_player(a, pid);
    if (p == NULL) {
        printf("ERR NO_PLAYER\n");
        return;
    }
    record_state(a);
    p->x = clamp_int(p->x + dx, 0, a->n - 1);
    p->y = clamp_int(p->y + dy, 0, a->n - 1);
    if (!in_zone(a, p->x, p->y)) {
        p->hp -= ZONE_TICK_DAMAGE;
        if (p->hp < 0) {
            p->hp = 0;
        }
    }
    if (p->hp == 0) {
        int px = p->x;
        int py = p->y;
        remove_player(a, pid);
        printf("OK MOVE %s %d %d 0\n", pid, px, py);
        return;
    }
    printf("OK MOVE %s %d %d %d\n", pid, p->x, p->y, p->hp);
}

void do_zone(Arena *a, char tokens[][TOKEN_LEN], int ntok) {
    int nw = 0;
    int nh = 0;
    (void)tokens;
    if (ntok != 1) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (a == NULL) {
        printf("ERR NO_INIT\n");
        return;
    }
    record_state(a);
    nw = a->zw / 2;
    if (nw < 2) {
        nw = 2;
    }
    nh = a->zh / 2;
    if (nh < 2) {
        nh = 2;
    }
    a->zw = nw;
    a->zh = nh;
    zone_damage(a, ZONE_SHRINK_DAMAGE);
    printf("OK ZONE %d %d %d\n", nw, nh, count_alive(a));
}

void do_attack(Arena *a, char tokens[][TOKEN_LEN], int ntok) {
    char aid[MAX_ID];
    char tid[MAX_ID];
    Player *att = NULL;
    Player *tgt = NULL;
    int dmg = 0;
    int thp = 0;
    if (ntok != 3) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!parse_id(tokens[1], aid) || !parse_id(tokens[2], tid)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (a == NULL) {
        printf("ERR NO_INIT\n");
        return;
    }
    if (strcmp(aid, tid) == 0) {
        printf("ERR SELF\n");
        return;
    }
    att = find_player(a, aid);
    tgt = find_player(a, tid);
    if (att == NULL || tgt == NULL) {
        printf("ERR NO_PLAYER\n");
        return;
    }
    if (chebyshev(att, tgt) > 1) {
        printf("ERR RANGE\n");
        return;
    }
    record_state(a);
    dmg = 8 + 3 * att->weapon - 2 * tgt->vest;
    if (dmg < 1) {
        dmg = 1;
    }
    tgt->hp -= dmg;
    if (tgt->hp < 0) {
        tgt->hp = 0;
    }
    thp = tgt->hp;
    if (thp == 0) {
        att->kills += 1;
        a->kills += 1;
        remove_player(a, tid);
    }
    printf("OK ATTACK %s %s %d %d %d\n", aid, tid, dmg, thp, count_alive(a));
}

void do_squad(Arena *a, char tokens[][TOKEN_LEN], int ntok) {
    char pid[MAX_ID];
    char name[MAX_ID];
    Player *p = NULL;
    if (ntok != 3) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!parse_id(tokens[1], pid) || !parse_id(tokens[2], name)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (a == NULL) {
        printf("ERR NO_INIT\n");
        return;
    }
    p = find_player(a, pid);
    if (p == NULL) {
        printf("ERR NO_PLAYER\n");
        return;
    }
    record_state(a);
    strcpy(p->squad, name);
    printf("OK SQUAD %s %s\n", pid, name);
}
