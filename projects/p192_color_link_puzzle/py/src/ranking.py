import mutations
import parser


def candidate_key(item):
    return (-item["gain"], item["steps"], item["r1"], item["c1"], item["r2"], item["c2"])


def collect_candidates(game):
    result = []
    for first in range(game.rows * game.cols):
        r1 = first // game.cols
        c1 = first % game.cols
        color = game.board[r1][c1]
        if color == 0:
            continue
        for second in range(first + 1, game.rows * game.cols):
            r2 = second // game.cols
            c2 = second % game.cols
            if game.board[r2][c2] != color:
                continue
            steps = mutations.shortest_path(game, r1, c1, r2, c2)
            if steps == 0:
                continue
            gain = 100 + 5 * color + 10 * (steps - 1)
            result.append({
                "r1": r1 + 1,
                "c1": c1 + 1,
                "r2": r2 + 1,
                "c2": c2 + 1,
                "color": color,
                "steps": steps,
                "gain": gain,
            })
    return result


def rank_links(game, tokens):
    if len(tokens) != 2:
        return [parser.fail("ARGS")]
    limit = parser.parse_int(tokens[1])
    if limit is None:
        return [parser.fail("ARG")]
    if not game.initialized:
        return [parser.fail("NOSTATE")]
    if limit < 1 or limit > 20:
        return [parser.fail("K")]
    candidates = collect_candidates(game)
    candidates.sort(key=candidate_key)
    chosen = candidates[:limit]
    lines = ["RANK %d" % len(chosen)]
    for index, item in enumerate(chosen, 1):
        lines.append("CAND %d %d %d %d %d %d %d %d" % (
            index, item["r1"], item["c1"], item["r2"], item["c2"],
            item["color"], item["steps"], item["gain"]))
    return lines
