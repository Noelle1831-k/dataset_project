"""Aggregate statistics and integer report formatting."""


def average_ticks(game):
    if game.level < 1:
        return 0
    return game.tot_ticks // game.level


def stars_left(game):
    return game.count_stars()


def format_stats(game):
    avg = average_ticks(game)
    return "STATS %d %d %d %d %d %d %d %d" % (
        game.level,
        game.score,
        game.tot_ticks,
        game.tot_moves,
        game.tot_blocked,
        game.tot_stars,
        stars_left(game),
        avg,
    )


def cmd_stats(game, args):
    if len(args) != 0:
        return "ERR ARGS"
    return format_stats(game)
