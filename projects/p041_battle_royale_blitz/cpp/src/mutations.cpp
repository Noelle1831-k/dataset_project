#include "app.hpp"

using namespace std;

static const int ZONE_TICK_DAMAGE = 5;
static const int ZONE_SHRINK_DAMAGE = 7;

string do_spawn(Arena *a, const vector<string> &args) {
    if (args.size() != 5) {
        return "ERR BAD_ARGS";
    }
    string pid;
    string squad;
    int x = 0;
    int y = 0;
    int hp = 0;
    if (!parse_id(args[0], pid) || !parse_id(args[4], squad)) {
        return "ERR BAD_ARGS";
    }
    if (!parse_int(args[1], x) || !parse_int(args[2], y) || !parse_int(args[3], hp)) {
        return "ERR BAD_ARGS";
    }
    if (a == NULL || a->n <= 0) {
        return "ERR NO_INIT";
    }
    if (has_player(*a, pid)) {
        return "ERR DUP_ID";
    }
    if (!in_bounds(*a, x, y)) {
        return "ERR RANGE";
    }
    if (hp < 1 || hp > 100) {
        return "ERR RANGE";
    }
    record(*a);
    a->players[pid] = make_player(pid, x, y, hp, squad);
    return "OK SPAWN " + pid;
}

string do_loot(Arena *a, const vector<string> &args) {
    if (args.size() != 3) {
        return "ERR BAD_ARGS";
    }
    string pid;
    int tier = 0;
    if (!parse_id(args[0], pid) || !parse_int(args[2], tier)) {
        return "ERR BAD_ARGS";
    }
    string kind = args[1];
    for (size_t i = 0; i < kind.size(); ++i) {
        if (kind[i] >= 'A' && kind[i] <= 'Z') {
            kind[i] = static_cast<char>(kind[i] + 32);
        }
    }
    if (kind != "weapon" && kind != "vest") {
        return "ERR BAD_ARGS";
    }
    int limit = kind == "weapon" ? 3 : 2;
    if (tier < 0 || tier > limit) {
        return "ERR RANGE";
    }
    if (a == NULL || a->n <= 0) {
        return "ERR NO_INIT";
    }
    Player *p = get_player(*a, pid);
    if (p == NULL) {
        return "ERR NO_PLAYER";
    }
    int cur = kind == "weapon" ? p->weapon : p->vest;
    if (tier <= cur) {
        return "OK LOOT " + pid + " " + to_string(cur);
    }
    record(*a);
    if (kind == "weapon") {
        p->weapon = tier;
    } else {
        p->vest = tier;
    }
    return "OK LOOT " + pid + " " + to_string(tier);
}

string do_move(Arena *a, const vector<string> &args) {
    if (args.size() != 3) {
        return "ERR BAD_ARGS";
    }
    string pid;
    int dx = 0;
    int dy = 0;
    if (!parse_id(args[0], pid) || !parse_int(args[1], dx) || !parse_int(args[2], dy)) {
        return "ERR BAD_ARGS";
    }
    if (a == NULL || a->n <= 0) {
        return "ERR NO_INIT";
    }
    Player *p = get_player(*a, pid);
    if (p == NULL) {
        return "ERR NO_PLAYER";
    }
    record(*a);
    int top = a->n - 1;
    p->x = clamp_int(p->x + dx, 0, top);
    p->y = clamp_int(p->y + dy, 0, top);
    if (!in_zone(*a, p->x, p->y)) {
        p->hp -= ZONE_TICK_DAMAGE;
        if (p->hp < 0) {
            p->hp = 0;
        }
    }
    if (p->hp == 0) {
        int px = p->x;
        int py = p->y;
        remove_player(*a, pid);
        return "OK MOVE " + pid + " " + to_string(px) + " " + to_string(py) + " 0";
    }
    return "OK MOVE " + pid + " " + to_string(p->x) + " " + to_string(p->y) + " " +
        to_string(p->hp);
}

string do_zone(Arena *a, const vector<string> &args) {
    if (!args.empty()) {
        return "ERR BAD_ARGS";
    }
    if (a == NULL || a->n <= 0) {
        return "ERR NO_INIT";
    }
    record(*a);
    int nw = a->zw / 2;
    if (nw < 2) {
        nw = 2;
    }
    int nh = a->zh / 2;
    if (nh < 2) {
        nh = 2;
    }
    a->zw = nw;
    a->zh = nh;
    zone_damage(*a, ZONE_SHRINK_DAMAGE);
    return "OK ZONE " + to_string(nw) + " " + to_string(nh) + " " + to_string(count_alive(*a));
}

string do_attack(Arena *a, const vector<string> &args) {
    if (args.size() != 2) {
        return "ERR BAD_ARGS";
    }
    string aid;
    string tid;
    if (!parse_id(args[0], aid) || !parse_id(args[1], tid)) {
        return "ERR BAD_ARGS";
    }
    if (a == NULL || a->n <= 0) {
        return "ERR NO_INIT";
    }
    if (aid == tid) {
        return "ERR SELF";
    }
    Player *att = get_player(*a, aid);
    Player *tgt = get_player(*a, tid);
    if (att == NULL || tgt == NULL) {
        return "ERR NO_PLAYER";
    }
    if (chebyshev(*att, *tgt) > 1) {
        return "ERR RANGE";
    }
    record(*a);
    int dmg = 8 + 3 * att->weapon - 2 * tgt->vest;
    if (dmg < 1) {
        dmg = 1;
    }
    tgt->hp -= dmg;
    if (tgt->hp < 0) {
        tgt->hp = 0;
    }
    int thp = tgt->hp;
    if (thp == 0) {
        att->kills += 1;
        a->kills += 1;
        remove_player(*a, tid);
    }
    return "OK ATTACK " + aid + " " + tid + " " + to_string(dmg) + " " +
        to_string(thp) + " " + to_string(count_alive(*a));
}

string do_squad(Arena *a, const vector<string> &args) {
    if (args.size() != 2) {
        return "ERR BAD_ARGS";
    }
    string pid;
    string name;
    if (!parse_id(args[0], pid) || !parse_id(args[1], name)) {
        return "ERR BAD_ARGS";
    }
    if (a == NULL || a->n <= 0) {
        return "ERR NO_INIT";
    }
    Player *p = get_player(*a, pid);
    if (p == NULL) {
        return "ERR NO_PLAYER";
    }
    record(*a);
    p->squad = name;
    return "OK SQUAD " + pid + " " + name;
}
