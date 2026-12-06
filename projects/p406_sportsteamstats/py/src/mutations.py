"""Create/update/delete state transitions with invariant checks."""

import parser
import store


class MutationError(Exception):
    def __init__(self, code):
        Exception.__init__(self, code)
        self.code = code


def find_game(app, gid):
    game = app.store.find(gid)
    if game is None:
        raise MutationError("ERR NO_ID")
    return game


def add_game(app, argv):
    if len(argv) != 7:
        raise MutationError("ERR SYNTAX")
    gid = parser.parse_positive(argv[1])
    team = parser.parse_team(argv[2])
    goals = parser.parse_non_negative(argv[3])
    assists = parser.parse_non_negative(argv[4])
    shots = parser.parse_non_negative(argv[5])
    poss = parser.parse_percent(argv[6])
    if gid is None or team is None or goals is None:
        raise MutationError("ERR ARG")
    if assists is None or shots is None or poss is None:
        raise MutationError("ERR ARG")
    if app.store.has(gid):
        raise MutationError("ERR DUP_ID")
    if app.store.size() >= app.store.capacity:
        raise MutationError("ERR ARG")
    game = store.Game(gid, team, goals, assists, shots, poss)
    app.store.insert(game)
    return ("add", game.clone())


def update_game(app, argv):
    if len(argv) != 4:
        raise MutationError("ERR SYNTAX")
    gid = parser.parse_positive(argv[1])
    if gid is None:
        raise MutationError("ERR ARG")
    field = argv[2]
    if not parser.is_field(field):
        raise MutationError("ERR ARG")
    game = find_game(app, gid)
    before = game.clone()
    if field == "team":
        value = parser.parse_team(argv[3])
        if value is None:
            raise MutationError("ERR ARG")
        game.team = value
    else:
        if field == "possession":
            value = parser.parse_percent(argv[3])
        else:
            value = parser.parse_non_negative(argv[3])
        if value is None:
            raise MutationError("ERR ARG")
        if field == "goals":
            game.goals = value
        elif field == "assists":
            game.assists = value
        elif field == "shots":
            game.shots = value
        else:
            game.possession = value
    return ("update", before)


def delete_game(app, argv):
    if len(argv) != 2:
        raise MutationError("ERR SYNTAX")
    gid = parser.parse_positive(argv[1])
    if gid is None:
        raise MutationError("ERR ARG")
    removed = app.store.remove(gid)
    if removed is None:
        raise MutationError("ERR NO_ID")
    return ("delete", removed)


def score_goals(app, argv):
    if len(argv) != 3:
        raise MutationError("ERR SYNTAX")
    gid = parser.parse_positive(argv[1])
    amount = parser.parse_positive(argv[2])
    if gid is None or amount is None:
        raise MutationError("ERR ARG")
    game = find_game(app, gid)
    before = game.clone()
    if game.goals + amount > 1000000:
        raise MutationError("ERR ARG")
    game.goals += amount
    return ("goal", before, amount)


def apply_add(app, game):
    if app.store.has(game.gid):
        return False
    return app.store.insert(game.clone())


def apply_goal(app, game, amount):
    target = app.store.find(game.gid)
    if target is None:
        return False
    target.goals += amount
    return True


def points_of(game):
    return game.points()
