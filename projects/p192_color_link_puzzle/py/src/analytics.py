import parser


def stats_lines(game):
    filled = game.filled()
    average = game.score // game.moves if game.moves > 0 else 0
    counts = game.color_counts()
    lines = [
        "STATS score=%d moves=%d adds=%d links=%d filled=%d empty=%d colors=%d avg_gain=%d" % (
            game.score, game.moves, game.adds, game.links,
            filled, game.empty(), len(counts), average)
    ]
    ordered = sorted(counts.items(), key=lambda pair: (-pair[1], pair[0]))
    for color, count in ordered:
        share = count * 10000 // filled if filled > 0 else 0
        lines.append("HIST %d %d %d" % (color, count, share))
    return lines


def handle_stats(game, tokens):
    if len(tokens) != 1:
        return [parser.fail("ARGS")]
    if not game.initialized:
        return [parser.fail("NOSTATE")]
    return stats_lines(game)
