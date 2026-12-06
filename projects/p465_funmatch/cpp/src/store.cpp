#include "app.hpp"

namespace {

const long long MODULUS = 2147483647LL;
const long long MULTIPLIER = 48271LL;

const char *const THEME_KEYS[4] = {"animals", "sports", "emojis", "space"};
const char *const PALETTES[4][6] = {
    {"cat", "dog", "owl", "fox", "bee", "frog"},
    {"ball", "bat", "net", "goal", "club", "race"},
    {"grin", "wink", "heart", "star", "moon", "spark"},
    {"mars", "comet", "orbit", "lunar", "nova", "titan"},
};

int themeIndex(const std::string &theme) {
    for (int i = 0; i < 4; i += 1) {
        if (theme == THEME_KEYS[i]) {
            return i;
        }
    }
    return -1;
}

long long nextRandom(long long state) {
    return (state * MULTIPLIER) % MODULUS;
}

}  // namespace

bool themeExists(const std::string &theme) {
    return themeIndex(theme) >= 0;
}

bool validateDims(int rows, int cols) {
    if (rows < 1 || rows > 8) {
        return false;
    }
    if (cols < 1 || cols > 8) {
        return false;
    }
    int area = rows * cols;
    if (area < 2 || area > MAX_CARDS) {
        return false;
    }
    return area % 2 == 0;
}

long long seedFor(const std::string &gid, const std::string &theme, int count) {
    long long state = 1;
    std::string material = gid + "|" + theme + "|" + std::to_string(count);
    for (size_t i = 0; i < material.size(); i += 1) {
        state = (state * 131 + static_cast<unsigned char>(material[i])) % MODULUS;
    }
    if (state <= 0) {
        state = 1;
    }
    return state;
}

std::vector<std::string> buildDeck(const std::string &theme, int count) {
    std::vector<std::string> deck;
    int palette = themeIndex(theme);
    int pairs = count / 2;
    for (int pair = 0; pair < pairs; pair += 1) {
        std::string symbol = std::string(PALETTES[palette][pair % 6]) + "-" + std::to_string(pair + 1);
        deck.push_back(symbol);
        deck.push_back(symbol);
    }
    return deck;
}

void shuffleDeck(std::vector<std::string> &deck, long long seed) {
    long long state = seed;
    for (int i = static_cast<int>(deck.size()) - 1; i > 0; i -= 1) {
        state = nextRandom(state);
        int j = static_cast<int>(state % (i + 1));
        if (i != j) {
            std::swap(deck[i], deck[j]);
        }
    }
}

Game createGame(const std::string &gid, const std::string &theme, int rows, int cols) {
    Game game;
    game.id = gid;
    game.theme = theme;
    game.rows = rows;
    game.cols = cols;
    game.count = rows * cols;
    game.cards = buildDeck(theme, game.count);
    shuffleDeck(game.cards, seedFor(gid, theme, game.count));
    game.state.assign(game.count, 0);
    game.score = 0;
    game.moves = 0;
    game.matches = 0;
    game.streak = 0;
    game.best = 0;
    game.pending = -1;
    game.status = "playing";
    return game;
}

Game *findGame(GameStore &store, const std::string &gid) {
    GameStore::iterator it = store.find(gid);
    if (it == store.end()) {
        return nullptr;
    }
    return &it->second;
}
