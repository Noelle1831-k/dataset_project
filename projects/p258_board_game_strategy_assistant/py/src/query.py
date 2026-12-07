from ranking import sort_players


def all_ranked(state):
    return sort_players(state.player_list())


def score_at_least(state, minimum):
    selected = []
    for player in state.player_list():
        if player.score >= minimum:
            selected.append(player)
    return sort_players(selected)


def top_ranked(state, amount):
    ordered = sort_players(state.player_list())
    if amount > len(ordered):
        amount = len(ordered)
    return ordered[:amount]


def find_player(state, pid):
    player = state.find(pid)
    if player is None:
        return None
    return player


def format_row(player):
    return "P %d %d %d %d %d %d" % (
        player.pid, player.pos, player.energy, player.score,
        player.laps, player.moves,
    )
