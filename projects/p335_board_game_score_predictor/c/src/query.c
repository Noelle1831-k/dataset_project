#include "app.h"

int matches_skill(const Player *player, int low, int high) {
    return player->skill >= low && player->skill <= high;
}

static int compare_pid(const void *left, const void *right) {
    const Player *first = (const Player *)left;
    const Player *second = (const Player *)right;
    if (first->pid < second->pid) {
        return -1;
    } else if (first->pid > second->pid) {
        return 1;
    }
    return 0;
}

void sort_by_pid(Player *players, int count) {
    qsort(players, (size_t)count, sizeof(Player), compare_pid);
}

int find_players(const Store *store, int low, int high, Player *out, int max_out) {
    int found = 0;
    for (int index = 0; index < store->count; ++index) {
        const Player *player = &store->players[index];
        if (matches_skill(player, low, high) && found < max_out) {
            out[found] = *player;
            found += 1;
        }
    }
    sort_by_pid(out, found);
    return found;
}

void format_player_line(const Player *player, char *buffer, size_t size) {
    snprintf(buffer, size, "PLAYER %d %s %d %d %d %s %d",
             player->pid, player->name, player->skill, player->form,
             player->exp, strategy_name(player->strategy), player->games);
}

void print_matches(const Player *hits, int count) {
    char buffer[256];
    for (int index = 0; index < count; ++index) {
        format_player_line(&hits[index], buffer, sizeof(buffer));
        printf("%s\n", buffer);
    }
    printf("FIND count=%d\n", count);
}
