#include "common.h"

bool srch_matches(const DomPlayer *player, const char *team,
                  const char *status)
{
    if (strcmp(team, "all") != 0 && strcmp(player->team, team) != 0) {
        return false;
    }
    if (strcmp(status, "active") == 0 && player->status != DOM_ACTIVE) {
        return false;
    }
    if (strcmp(status, "down") == 0 && player->status != DOM_DOWN) {
        return false;
    }
    return true;
}

static bool srch_less(const DomPlayer *left, const DomPlayer *right,
                      const char *mode)
{
    int left_score = dom_score(left);
    int right_score = dom_score(right);
    int comparison;

    if (strcmp(mode, "wins") == 0) {
        if (left->wins != right->wins) {
            return left->wins > right->wins;
        }
        if (left_score != right_score) {
            return left_score > right_score;
        }
        if (left->damage != right->damage) {
            return left->damage > right->damage;
        }
        return strcmp(left->pid, right->pid) < 0;
    }
    if (strcmp(mode, "damage") == 0) {
        if (left->damage != right->damage) {
            return left->damage > right->damage;
        }
        if (left_score != right_score) {
            return left_score > right_score;
        }
        if (left->wins != right->wins) {
            return left->wins > right->wins;
        }
        return strcmp(left->pid, right->pid) < 0;
    }
    if (strcmp(mode, "id") == 0) {
        comparison = strcmp(left->pid, right->pid);
        return comparison < 0;
    }
    if (left_score != right_score) {
        return left_score > right_score;
    }
    if (left->wins != right->wins) {
        return left->wins > right->wins;
    }
    if (left->damage != right->damage) {
        return left->damage > right->damage;
    }
    return strcmp(left->pid, right->pid) < 0;
}

size_t srch_rank(const Registry *registry, const char *team,
                 const char *status, const char *mode, int limit,
                 DomPlayer *out, size_t out_capacity)
{
    DomPlayer eligible[AD_MAX_PLAYERS];
    size_t count = 0;
    size_t i;
    size_t j;
    size_t selected;

    for (i = 0; i < registry->count; i++) {
        if (srch_matches(&registry->players[i], team, status)) {
            dom_clone(&eligible[count], &registry->players[i]);
            count++;
        }
    }
    for (i = 1; i < count; i++) {
        DomPlayer moving = eligible[i];
        j = i;
        while (j > 0 && srch_less(&moving, &eligible[j - 1], mode)) {
            eligible[j] = eligible[j - 1];
            j--;
        }
        eligible[j] = moving;
    }
    selected = count;
    if (selected > (size_t)limit) {
        selected = (size_t)limit;
    }
    if (selected > out_capacity) {
        selected = out_capacity;
    }
    for (i = 0; i < selected; i++) {
        dom_clone(&out[i], &eligible[i]);
    }
    return selected;
}
