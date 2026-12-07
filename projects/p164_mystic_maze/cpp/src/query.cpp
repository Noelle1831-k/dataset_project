#include "app.hpp"

int chamberAt(const GameState &state, int pos) {
    if (pos < 1 || pos > state.n) {
        return -1;
    }
    return pos - 1;
}

int trapDamage(const GameState &state, int pos, int defense) {
    int idx = chamberAt(state, pos);
    if (idx < 0) {
        return 0;
    }
    int raw = state.chambers[idx].danger - defense;
    if (raw <= 0) {
        return 0;
    }
    return (raw + 1) / 2;
}

int dangerSum(const GameState &state) {
    int total = 0;
    for (int i = 0; i < state.n; ++i) {
        total += state.chambers[i].danger;
    }
    return total;
}

int medianDanger(const GameState &state) {
    if (state.n < 1) {
        return 0;
    }
    int values[MAX_CHAMBERS];
    for (int i = 0; i < state.n; ++i) {
        values[i] = state.chambers[i].danger;
    }
    for (int i = 1; i < state.n; ++i) {
        int key = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = key;
    }
    return values[(state.n - 1) / 2];
}

int aliveCount(const GameState &state) {
    int count = 0;
    for (int i = 0; i < state.heroCount; ++i) {
        if (state.heroes[i].alive) {
            count += 1;
        }
    }
    return count;
}

int topHeroId(const GameState &state) {
    const Hero *best = NULL;
    for (int i = 0; i < state.heroCount; ++i) {
        const Hero *hero = &state.heroes[i];
        if (best == NULL) {
            best = hero;
            continue;
        }
        if (hero->score > best->score) {
            best = hero;
        } else if (hero->score == best->score && hero->id < best->id) {
            best = hero;
        }
    }
    if (best == NULL) {
        return 0;
    }
    return best->id;
}
