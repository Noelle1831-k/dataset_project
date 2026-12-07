"""Create, update and delete state transitions with invariant checks."""

import parser
import store as store_mod
import history

MIN_PLAYERS = 1
MAX_PLAYERS = 20
MIN_DURATION = 5
MAX_DURATION = 600
MIN_COMPLEXITY = 1
MAX_COMPLEXITY = 5
MAX_RATING = 100


def build_game(tokens):
    """Validate the eight ADD payload tokens and return a record or None."""
    game_id = tokens[1]
    if not parser.is_ident(game_id):
        return "ERR BAD_ID"
    name = tokens[2]
    if not parser.is_word(name, parser.MAX_NAME_LEN):
        return "ERR BAD_ARGS"
    theme = tokens[8]
    if not parser.is_word(theme, parser.MAX_THEME_LEN):
        return "ERR BAD_ARGS"
    numbers = []
    for position in range(3, 8):
        value = parser.parse_int(tokens[position])
        if value is None:
            return "ERR BAD_ARGS"
        numbers.append(value)
    minp, maxp, dur, cx, rating = numbers
    if minp < MIN_PLAYERS or maxp > MAX_PLAYERS or minp > maxp:
        return "ERR BAD_RANGE"
    if dur < MIN_DURATION or dur > MAX_DURATION:
        return "ERR BAD_RANGE"
    if cx < MIN_COMPLEXITY or cx > MAX_COMPLEXITY:
        return "ERR BAD_RANGE"
    if rating < 0 or rating > MAX_RATING:
        return "ERR BAD_RANGE"
    return {
        "id": game_id,
        "name": name,
        "minp": minp,
        "maxp": maxp,
        "dur": dur,
        "cx": cx,
        "rating": rating,
        "theme": theme,
    }


def cmd_add(store, tokens):
    """ADD <id> <name> <minp> <maxp> <dur> <cx> <rating> <theme>."""
    if len(tokens) != 9:
        return ["ERR BAD_ARGS"]
    game = build_game(tokens)
    if isinstance(game, str):
        return [game]
    if store_mod.find_game(store, game["id"]) is not None:
        return ["ERR DUP_ID"]
    if store_mod.game_count(store) >= store_mod.MAX_GAMES:
        return ["ERR FULL"]
    store_mod.insert_game(store, game)
    history.push_record(store, {"kind": history.K_ADD, "id": game["id"]})
    store["adds"] += 1
    return ["OK ADD " + game["id"]]


def cmd_pref(store, tokens):
    """PREF <players> <duration> <complexity> <theme>."""
    if len(tokens) != 5:
        return ["ERR BAD_ARGS"]
    numbers = []
    for position in range(1, 4):
        value = parser.parse_int(tokens[position])
        if value is None:
            return ["ERR BAD_VALUE"]
        numbers.append(value)
    players, dur, cx = numbers
    theme = tokens[4]
    if players < MIN_PLAYERS or players > MAX_PLAYERS:
        return ["ERR BAD_VALUE"]
    if dur < MIN_DURATION or dur > MAX_DURATION:
        return ["ERR BAD_VALUE"]
    if cx < MIN_COMPLEXITY or cx > MAX_COMPLEXITY:
        return ["ERR BAD_VALUE"]
    if not parser.is_word(theme, parser.MAX_THEME_LEN):
        return ["ERR BAD_VALUE"]
    prefs = store["prefs"]
    history.push_record(
        store,
        {
            "kind": history.K_PREF,
            "old_prefs": [prefs["players"], prefs["dur"], prefs["cx"]],
            "old_theme": prefs["theme"],
        },
    )
    prefs["players"] = players
    prefs["dur"] = dur
    prefs["cx"] = cx
    prefs["theme"] = theme
    return ["OK PREF {} {} {} {}".format(players, dur, cx, theme)]


def numeric_ok(field, value, game):
    """Field-specific range and cross-field invariant checks."""
    if field == parser.F_MINP:
        return MIN_PLAYERS <= value <= MAX_PLAYERS and value <= game["maxp"]
    if field == parser.F_MAXP:
        return MIN_PLAYERS <= value <= MAX_PLAYERS and value >= game["minp"]
    if field == parser.F_DUR:
        return MIN_DURATION <= value <= MAX_DURATION
    if field == parser.F_CX:
        return MIN_COMPLEXITY <= value <= MAX_COMPLEXITY
    if field == parser.F_RATING:
        return 0 <= value <= MAX_RATING
    return False


def cmd_update(store, tokens):
    """UPDATE <id> <field> <value>."""
    if len(tokens) != 4:
        return ["ERR BAD_ARGS"]
    game = store_mod.find_game(store, tokens[1])
    if game is None:
        return ["ERR NO_GAME"]
    field = parser.field_id(tokens[2])
    if field == 0:
        return ["ERR BAD_FIELD"]
    raw = tokens[3]
    old_int = 0
    old_str = ""
    if field == parser.F_NAME:
        if not parser.is_word(raw, parser.MAX_NAME_LEN):
            return ["ERR BAD_VALUE"]
        old_str = game["name"]
    elif field == parser.F_THEME:
        if not parser.is_word(raw, parser.MAX_THEME_LEN):
            return ["ERR BAD_VALUE"]
        old_str = game["theme"]
    else:
        value = parser.parse_int(raw)
        if value is None or not numeric_ok(field, value, game):
            return ["ERR BAD_VALUE"]
        old_int = game[tokens[2]]
    history.push_record(
        store,
        {
            "kind": history.K_UPDATE,
            "id": game["id"],
            "field": field,
            "old_int": old_int,
            "old_str": old_str,
        },
    )
    if field == parser.F_NAME:
        game["name"] = raw
    elif field == parser.F_THEME:
        game["theme"] = raw
    else:
        game[tokens[2]] = value
    return ["OK UPDATE {} {} {}".format(game["id"], tokens[2], raw)]


def cmd_del(store, tokens):
    """DEL <id>."""
    if len(tokens) != 2:
        return ["ERR BAD_ARGS"]
    game = store_mod.find_game(store, tokens[1])
    if game is None:
        return ["ERR NO_GAME"]
    snapshot = store_mod.clone_game(game)
    store_mod.remove_game(store, tokens[1])
    history.push_record(
        store, {"kind": history.K_DEL, "id": snapshot["id"], "snapshot": snapshot}
    )
    return ["OK DEL " + snapshot["id"]]
