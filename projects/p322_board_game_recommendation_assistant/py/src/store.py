"""Entity containers, capacity limits and catalogue lookups."""

import parser

MAX_GAMES = 200
MAX_HISTORY = 512

DEFAULT_PLAYERS = 4
DEFAULT_DURATION = 60
DEFAULT_COMPLEXITY = 3
DEFAULT_THEME = "any"


def new_store():
    """Build a fresh engine state with default preferences."""
    return {
        "games": [],
        "prefs": {
            "players": DEFAULT_PLAYERS,
            "dur": DEFAULT_DURATION,
            "cx": DEFAULT_COMPLEXITY,
            "theme": DEFAULT_THEME,
        },
        "hist": [],
        "adds": 0,
        "undos": 0,
    }


def clone_game(game):
    """Detached copy used by undo snapshots."""
    return {
        "id": game["id"],
        "name": game["name"],
        "minp": game["minp"],
        "maxp": game["maxp"],
        "dur": game["dur"],
        "cx": game["cx"],
        "rating": game["rating"],
        "theme": game["theme"],
    }


def find_game(store, game_id):
    """Linear index scan; returns the live record or None."""
    for game in store["games"]:
        if game["id"] == game_id:
            return game
    return None


def index_of(store, game_id):
    """Position of a game inside the ordered catalogue, -1 when absent."""
    index = 0
    for game in store["games"]:
        if game["id"] == game_id:
            return index
        index += 1
    return -1


def insert_game(store, game):
    """Append a record while honouring the catalogue capacity."""
    if len(store["games"]) >= MAX_GAMES:
        return False
    store["games"].append(clone_game(game))
    return True


def remove_game(store, game_id):
    """Delete by key, reporting whether a record was actually removed."""
    position = index_of(store, game_id)
    if position < 0:
        return False
    del store["games"][position]
    return True


def history_depth(store):
    """Number of replayable inverse records currently stacked."""
    return len(store["hist"])


def game_count(store):
    """Current occupancy of the catalogue."""
    return len(store["games"])
