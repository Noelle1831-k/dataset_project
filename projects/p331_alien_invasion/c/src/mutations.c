#include "app.h"

bool initialize_cmd(Game *game, char tokens[][TOKEN_SIZE], int count,
                    char *out, size_t out_size) {
    if (!exact_count(count, 4)) {
        snprintf(out, out_size, "ERR ARG");
        return false;
    }
    int energy = 0;
    int ammo = 0;
    int capacity = 0;
    if (!parse_integer(tokens[1], 0, 10000, &energy) ||
        !parse_integer(tokens[2], 0, 10000, &ammo) ||
        !parse_integer(tokens[3], 1, 50, &capacity)) {
        snprintf(out, out_size, "ERR ARG");
        return false;
    }
    game_reset(game, energy, ammo, capacity);
    snprintf(out, out_size, "OK INIT base=100 energy=%d ammo=%d capacity=%d",
             energy, ammo, capacity);
    return true;
}

bool deploy_cmd(Game *game, char tokens[][TOKEN_SIZE], int count,
                char *out, size_t out_size) {
    if (!exact_count(count, 6)) {
        snprintf(out, out_size, "ERR ARG");
        return false;
    }
    if (!valid_id(tokens[1])) {
        snprintf(out, out_size, "ERR ID");
        return false;
    }
    int lane = 0;
    int distance = 0;
    int hp = 0;
    int threat = 0;
    if (!parse_integer(tokens[2], 0, 7, &lane) ||
        !parse_integer(tokens[3], 1, 100, &distance) ||
        !parse_integer(tokens[4], 1, 500, &hp) ||
        !parse_integer(tokens[5], 1, 100, &threat)) {
        snprintf(out, out_size, "ERR ARG");
        return false;
    }
    if (game->over) {
        snprintf(out, out_size, "ERR OVER");
        return false;
    }
    if (active_count(game) >= game->capacity) {
        snprintf(out, out_size, "ERR CAP");
        return false;
    }
    if (game_find_index(game, tokens[1]) >= 0) {
        snprintf(out, out_size, "ERR DUP");
        return false;
    }
    int speed = 1 + threat / 20;
    if (speed > 5) {
        speed = 5;
    }
    Alien alien;
    strcpy(alien.ident, tokens[1]);
    alien.lane = lane;
    alien.distance = distance;
    alien.hp = hp;
    alien.threat = threat;
    alien.speed = speed;
    game_add(game, &alien);
    snprintf(out, out_size, "OK DEPLOY %s %d", tokens[1], active_count(game));
    return true;
}

bool fire_cmd(Game *game, char tokens[][TOKEN_SIZE], int count,
              char *out, size_t out_size) {
    if (!exact_count(count, 3)) {
        snprintf(out, out_size, "ERR ARG");
        return false;
    }
    if (!valid_id(tokens[1])) {
        snprintf(out, out_size, "ERR ID");
        return false;
    }
    int power = 0;
    if (!parse_power(tokens[2], &power)) {
        snprintf(out, out_size, "ERR ARG");
        return false;
    }
    if (game->over) {
        snprintf(out, out_size, "ERR OVER");
        return false;
    }
    int index = game_find_index(game, tokens[1]);
    if (index < 0) {
        snprintf(out, out_size, "ERR NOID");
        return false;
    }
    if (game->ammo <= 0) {
        snprintf(out, out_size, "ERR AMMO");
        return false;
    }
    if (game->energy < power) {
        snprintf(out, out_size, "ERR ENERGY");
        return false;
    }
    game->ammo -= 1;
    game->energy -= power;
    Alien *alien = &game->aliens[index];
    if (power >= alien->hp) {
        int gain = alien->threat * 10 + (100 - alien->distance);
        game->score += gain;
        game->kills += 1;
        game_remove(game, tokens[1]);
        snprintf(out, out_size, "OK FIRE %s KILL %d", tokens[1], gain);
        return true;
    }
    alien->hp -= power;
    snprintf(out, out_size, "OK FIRE %s HIT %d", tokens[1], alien->hp);
    return true;
}

bool advance_cmd(Game *game, char tokens[][TOKEN_SIZE], int count,
                 char *out, size_t out_size) {
    if (!exact_count(count, 2)) {
        snprintf(out, out_size, "ERR ARG");
        return false;
    }
    int ticks = 0;
    if (!parse_integer(tokens[1], 1, 10, &ticks)) {
        snprintf(out, out_size, "ERR ARG");
        return false;
    }
    if (game->over) {
        snprintf(out, out_size, "ERR OVER");
        return false;
    }
    int breaches_now = 0;
    int tick = 0;
    while (tick < ticks) {
        tick += 1;
        int index = 0;
        while (index < game->active) {
            Alien *alien = &game->aliens[index];
            alien->distance -= alien->speed;
            if (alien->distance <= 0) {
                game->base -= alien->threat;
                if (game->base < 0) {
                    game->base = 0;
                }
                game->breaches += 1;
                breaches_now += 1;
                game_remove(game, alien->ident);
            } else {
                index += 1;
            }
        }
        if (game->base == 0) {
            game->over = true;
            break;
        }
    }
    snprintf(out, out_size, "OK ADVANCE breaches=%d active=%d base=%d",
             breaches_now, active_count(game), game->base);
    return true;
}
