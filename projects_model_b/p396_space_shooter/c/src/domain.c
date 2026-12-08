#include "common.h"

static void copy_text(char *dst, size_t size, const char *src) {
    if (size == 0) {
        return;
    }
    size_t length = strlen(src);
    if (length >= size) {
        length = size - 1;
    }
    memcpy(dst, src, length);
    dst[length] = '\0';
}

Ship dom_build_ship(int64_t power, int64_t hull, int64_t shield) {
    Ship ship;
    memset(&ship, 0, sizeof(ship));
    ship.x = 500;
    ship.y = 500;
    ship.power = power;
    ship.hull = hull;
    ship.shield = shield;
    ship.fuel = 100;
    return ship;
}

Enemy dom_build_enemy(const char *ident, const char *kind, int64_t x, int64_t y, int64_t hp) {
    Enemy enemy;
    memset(&enemy, 0, sizeof(enemy));
    copy_text(enemy.ident, sizeof(enemy.ident), ident);
    copy_text(enemy.kind, sizeof(enemy.kind), kind);
    copy_text(enemy.status, sizeof(enemy.status), "active");
    enemy.x = x;
    enemy.y = y;
    enemy.hp = hp;
    enemy.max_hp = hp;
    return enemy;
}

bool dom_valid_kind(const char *kind) {
    return strcmp(kind, "scout") == 0 || strcmp(kind, "fighter") == 0 ||
           strcmp(kind, "boss") == 0;
}

bool dom_valid_status(const char *status) {
    return strcmp(status, "active") == 0 || strcmp(status, "destroyed") == 0;
}

int64_t dom_kind_rank(const char *kind) {
    if (strcmp(kind, "boss") == 0) {
        return 3;
    }
    if (strcmp(kind, "fighter") == 0) {
        return 2;
    }
    return 1;
}

void dom_kill_reward(const Enemy *enemy, int64_t *points, int64_t *credits) {
    int64_t base = 100;
    if (strcmp(enemy->kind, "fighter") == 0) {
        base = 250;
    }
    if (strcmp(enemy->kind, "boss") == 0) {
        base = 1000;
    }
    *points = base + enemy->max_hp * 2;
    *credits = base / 10;
}
