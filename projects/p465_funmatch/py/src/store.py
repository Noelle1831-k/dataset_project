"""Themed symbol palettes, deterministic deck construction and the game store."""

MODULUS = 2147483647
MULTIPLIER = 48271
MAX_GAMES = 200
MAX_CARDS = 64
HISTORY_LIMIT = 32

THEMES = {
    "animals": ["cat", "dog", "owl", "fox", "bee", "frog"],
    "sports": ["ball", "bat", "net", "goal", "club", "race"],
    "emojis": ["grin", "wink", "heart", "star", "moon", "spark"],
    "space": ["mars", "comet", "orbit", "lunar", "nova", "titan"],
}


def theme_exists(theme):
    return theme in THEMES


def validate_dims(rows, cols):
    """Accept a grid whose area is even, non-zero and within the card budget."""
    if rows < 1 or rows > 8:
        return False
    if cols < 1 or cols > 8:
        return False
    area = rows * cols
    if area < 2 or area > MAX_CARDS:
        return False
    return area % 2 == 0


def seed_for(gid, theme, count):
    """Fold the game identity into a non-zero Park-Miller seed."""
    state = 1
    for ch in gid + "|" + theme + "|" + str(count):
        state = (state * 131 + ord(ch)) % MODULUS
    if state <= 0:
        state = 1
    return state


def next_random(state):
    return (state * MULTIPLIER) % MODULUS


def build_deck(theme, count):
    """Each pair gets one unique symbol that occurs exactly twice."""
    palette = THEMES[theme]
    pairs = count // 2
    deck = []
    for pair in range(pairs):
        symbol = palette[pair % len(palette)] + "-" + str(pair + 1)
        deck.append(symbol)
        deck.append(symbol)
    return deck


def shuffle_deck(deck, seed):
    """Fisher-Yates driven by the portable integer LCG."""
    state = seed
    for i in range(len(deck) - 1, 0, -1):
        state = next_random(state)
        j = state % (i + 1)
        if i != j:
            deck[i], deck[j] = deck[j], deck[i]


def create_game(gid, theme, rows, cols):
    count = rows * cols
    deck = build_deck(theme, count)
    shuffle_deck(deck, seed_for(gid, theme, count))
    return {
        "id": gid,
        "theme": theme,
        "rows": rows,
        "cols": cols,
        "count": count,
        "cards": deck,
        "state": [0] * count,
        "score": 0,
        "moves": 0,
        "matches": 0,
        "streak": 0,
        "best": 0,
        "pending": -1,
        "status": "playing",
        "history": [],
    }


def find_game(store, gid):
    return store.get(gid)


def add_game(store, game):
    if len(store) >= MAX_GAMES:
        return False
    store[game["id"]] = game
    return True


def remove_game(store, gid):
    if gid not in store:
        return False
    del store[gid]
    return True


def all_games(store):
    return list(store.values())
