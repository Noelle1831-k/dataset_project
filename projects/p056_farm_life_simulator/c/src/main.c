#include "app.h"

static void print_state(const Farm *farm, const History *history) {
    printf("STATE day=%lld season=%s weather=%s cash=%lld energy=%lld xp=%lld level=%lld\n",
           farm->day, SEASON_NAMES[farm->season],
           WEATHER_NAMES[farm->day % NUM_WEATHERS], farm->cash, farm->energy,
           farm->xp, farm_level(farm));
    long long animal_units = 0;
    for (int i = 0; i < farm->animal_count; i += 1) {
        animal_units += farm->animals[i].qty;
    }
    printf("FARM crops=%d animals=%lld\n", farm->crop_count, animal_units);
    printf("GOODS");
    for (int good = 0; good < NUM_GOODS; good += 1) {
        printf(" %s=%lld", GOOD_NAMES[good], farm->stock[good]);
    }
    printf("\n");
    printf("HISTORY depth=%d\n", history_depth(history));
}

static void run_query(const Farm *farm, char tokens[][TOKEN_LEN], int count) {
    if (count < 2 || count > 3) {
        printf("ERR ARGS\n");
        return;
    }
    char category[TOKEN_LEN];
    char mode[TOKEN_LEN];
    upper_text(tokens[1], category, sizeof(category));
    mode[0] = '\0';
    if (count == 3) {
        upper_text(tokens[2], mode, sizeof(mode));
    }
    if (strcmp(category, "CROPS") == 0) {
        if (mode[0] != '\0' && strcmp(mode, "READY") != 0 && strcmp(mode, "GROWING") != 0) {
            printf("ERR ARGS\n");
            return;
        }
        query_crops(farm, mode);
        return;
    }
    if (strcmp(category, "ANIMALS") == 0) {
        if (mode[0] != '\0' && strcmp(mode, "YOUNG") != 0 && strcmp(mode, "PRODUCING") != 0) {
            printf("ERR ARGS\n");
            return;
        }
        query_animals(farm, mode);
        return;
    }
    if (strcmp(category, "INVENTORY") == 0) {
        if (mode[0] != '\0') {
            printf("ERR ARGS\n");
            return;
        }
        query_inventory(farm);
        return;
    }
    if (strcmp(category, "MARKET") == 0) {
        if (mode[0] != '\0') {
            printf("ERR ARGS\n");
            return;
        }
        query_market(farm);
        return;
    }
    printf("ERR UNKNOWN\n");
}

static bool process_command(Farm *farm, History *history,
                            char tokens[][TOKEN_LEN], int count) {
    char command[TOKEN_LEN];
    upper_text(tokens[0], command, sizeof(command));
    if (strcmp(command, "QUIT") == 0) {
        return false;
    }
    if (strcmp(command, "INIT") == 0) {
        if (count != 4) {
            printf("ERR ARGS\n");
            return true;
        }
        long long cash = 0;
        long long energy = 0;
        bool cash_ok = parse_integer(tokens[1], &cash);
        bool energy_ok = parse_integer(tokens[2], &energy);
        int season = index_in(SEASON_NAMES, NUM_SEASONS, tokens[3]);
        if (!cash_ok || !energy_ok || cash < 0 || energy < 0 || season < 0) {
            printf("ERR ARGS\n");
            return true;
        }
        init_farm(farm, cash, energy, season);
        history_clear(history);
        printf("OK INIT day=0 cash=%lld energy=%lld season=%s\n",
               cash, energy, SEASON_NAMES[season]);
        return true;
    }
    if (farm->day < 0) {
        printf("ERR NO_INIT\n");
        return true;
    }
    if (strcmp(command, "PLANT") == 0) {
        if (count != 3) {
            printf("ERR ARGS\n");
        } else {
            long long qty = 0;
            bool parsed = parse_integer(tokens[2], &qty);
            int kind = index_in(CROP_NAMES, NUM_CROP_KINDS, tokens[1]);
            if (!parsed || kind < 0) {
                printf("ERR ARGS\n");
            } else {
                Farm before = *farm;
                char message[512];
                bool ok = plant(farm, kind, qty, message, sizeof(message));
                if (ok) {
                    history_push(history, &before);
                }
                printf("%s\n", message);
            }
        }
    } else if (strcmp(command, "STEP") == 0) {
        if (count != 2) {
            printf("ERR ARGS\n");
        } else {
            long long days = 0;
            bool parsed = parse_integer(tokens[1], &days);
            if (!parsed) {
                printf("ERR ARGS\n");
            } else {
                Farm before = *farm;
                char message[512];
                bool ok = step(farm, days, message, sizeof(message));
                if (ok) {
                    history_push(history, &before);
                }
                printf("%s\n", message);
            }
        }
    } else if (strcmp(command, "HARVEST") == 0) {
        if (count != 2) {
            printf("ERR ARGS\n");
        } else {
            long long crop_id = 0;
            bool parsed = parse_integer(tokens[1], &crop_id);
            if (!parsed) {
                printf("ERR ARGS\n");
            } else {
                Farm before = *farm;
                char message[512];
                bool ok = harvest(farm, crop_id, message, sizeof(message));
                if (ok) {
                    history_push(history, &before);
                }
                printf("%s\n", message);
            }
        }
    } else if (strcmp(command, "BUY") == 0) {
        if (count != 3) {
            printf("ERR ARGS\n");
        } else {
            long long qty = 0;
            bool parsed = parse_integer(tokens[2], &qty);
            int kind = index_in(ANIMAL_NAMES, NUM_ANIMAL_KINDS, tokens[1]);
            if (!parsed || kind < 0) {
                printf("ERR ARGS\n");
            } else {
                Farm before = *farm;
                char message[512];
                bool ok = buy(farm, kind, qty, message, sizeof(message));
                if (ok) {
                    history_push(history, &before);
                }
                printf("%s\n", message);
            }
        }
    } else if (strcmp(command, "SELL") == 0) {
        if (count != 3) {
            printf("ERR ARGS\n");
        } else {
            long long qty = 0;
            bool parsed = parse_integer(tokens[2], &qty);
            int good = index_in(GOOD_NAMES, NUM_GOODS, tokens[1]);
            if (!parsed || good < 0) {
                printf("ERR ARGS\n");
            } else {
                Farm before = *farm;
                char message[512];
                bool ok = sell(farm, good, qty, message, sizeof(message));
                if (ok) {
                    history_push(history, &before);
                }
                printf("%s\n", message);
            }
        }
    } else if (strcmp(command, "UNDO") == 0) {
        if (count != 1) {
            printf("ERR ARGS\n");
        } else if (!history_undo(history, farm)) {
            printf("ERR NO_HISTORY\n");
        } else {
            printf("OK UNDO day=%lld cash=%lld energy=%lld\n",
                   farm->day, farm->cash, farm->energy);
        }
    } else if (strcmp(command, "STATE") == 0) {
        if (count != 1) {
            printf("ERR ARGS\n");
        } else {
            print_state(farm, history);
        }
    } else if (strcmp(command, "QUERY") == 0) {
        run_query(farm, tokens, count);
    } else if (strcmp(command, "STATS") == 0) {
        if (count != 1) {
            printf("ERR ARGS\n");
        } else {
            char lines[8][160];
            int stats_count = stats_text(farm, lines, 8);
            for (int i = 0; i < stats_count; i += 1) {
                printf("%s\n", lines[i]);
            }
            int rank_count = rank_lines(farm, lines, 8);
            for (int i = 0; i < rank_count; i += 1) {
                printf("%s\n", lines[i]);
            }
        }
    } else {
        printf("ERR UNKNOWN\n");
    }
    return true;
}

int main(void) {
    Farm farm;
    init_farm(&farm, 0, 0, 0);
    farm.day = -1;
    History history;
    history_clear(&history);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_LEN];
        int count = tokenize_line(line, tokens);
        if (count == 0) {
            continue;
        }
        if (!process_command(&farm, &history, tokens, count)) {
            break;
        }
    }
    return 0;
}
