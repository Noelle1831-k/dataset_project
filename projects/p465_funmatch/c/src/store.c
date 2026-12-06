#include "app.h"

static const char *const THEME_KEYS[4] = {"animals", "sports", "emojis", "space"};
static const char *const PALETTES[4][6] = {
    {"cat", "dog", "owl", "fox", "bee", "frog"},
    {"ball", "bat", "net", "goal", "club", "race"},
    {"grin", "wink", "heart", "star", "moon", "spark"},
    {"mars", "comet", "orbit", "lunar", "nova", "titan"},
};

static const long long MODULUS = 2147483647LL;
static const long long MULTIPLIER = 48271LL;

static int theme_index(const char *theme) {
    int i = 0;
    while (i < 4) {
        if (strcmp(theme, THEME_KEYS[i]) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int theme_exists(const char *theme) {
    return theme_index(theme) >= 0;
}

int valid_dims(int rows, int cols) {
    int area = 0;
    if (rows < 1 || rows > 8) {
        return 0;
    }
    if (cols < 1 || cols > 8) {
        return 0;
    }
    area = rows * cols;
    if (area < 2 || area > MAX_CARDS) {
        return 0;
    }
    return area % 2 == 0;
}

long long seed_for(const char *gid, const char *theme, int count) {
    long long state = 1;
    char material[64];
    size_t i = 0;
    snprintf(material, sizeof(material), "%s|%s|%d", gid, theme, count);
    while (material[i] != '\0') {
        state = (state * 131 + (unsigned char)material[i]) % MODULUS;
        i += 1;
    }
    if (state <= 0) {
        state = 1;
    }
    return state;
}

void build_deck(const char *theme, int count, char cards[][MAX_SYMBOL]) {
    int palette = theme_index(theme);
    int pairs = count / 2;
    int pair = 0;
    while (pair < pairs) {
        snprintf(cards[pair * 2], MAX_SYMBOL, "%s-%d", PALETTES[palette][pair % 6], pair + 1);
        snprintf(cards[pair * 2 + 1], MAX_SYMBOL, "%s-%d", PALETTES[palette][pair % 6], pair + 1);
        pair += 1;
    }
}

void shuffle_deck(char cards[][MAX_SYMBOL], int count, long long seed) {
    long long state = seed;
    int i = count - 1;
    while (i > 0) {
        int j = 0;
        char scratch[MAX_SYMBOL];
        state = (state * MULTIPLIER) % MODULUS;
        j = (int)(state % (i + 1));
        if (i != j) {
            memcpy(scratch, cards[i], MAX_SYMBOL);
            memcpy(cards[i], cards[j], MAX_SYMBOL);
            memcpy(cards[j], scratch, MAX_SYMBOL);
        }
        i -= 1;
    }
}

void init_game(Game *game, const char *gid, const char *theme, int rows, int cols) {
    memset(game, 0, sizeof(Game));
    snprintf(game->id, MAX_ID, "%s", gid);
    snprintf(game->theme, MAX_THEME, "%s", theme);
    game->rows = rows;
    game->cols = cols;
    game->count = rows * cols;
    build_deck(theme, game->count, game->cards);
    shuffle_deck(game->cards, game->count, seed_for(gid, theme, game->count));
    game->score = 0;
    game->pending = -1;
    snprintf(game->status, sizeof(game->status), "%s", "playing");
    game->history_count = 0;
}

int find_index(GameStore *store, const char *gid) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->games[index].id, gid) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

Game *find_game(GameStore *store, const char *gid) {
    int index = find_index(store, gid);
    if (index < 0) {
        return NULL;
    }
    return &store->games[index];
}

void remove_game(GameStore *store, int index) {
    int tail = store->count - index - 1;
    if (tail > 0) {
        memmove(&store->games[index], &store->games[index + 1], (size_t)tail * sizeof(Game));
    }
    store->count -= 1;
}
