"""Statistical rollups, basis-point progress and canonical line formatting."""


def progress_bps(cleared, target):
    """Return non-negative completion progress in basis points, capped at 10000."""
    if target <= 0:
        return 0
    return min(10000, cleared * 10000 // target)


def render_init(info):
    return "INIT OK W={0} H={1} MOVES={2} TARGET={3}".format(
        info["w"], info["h"], info["moves"], info["target"]
    )


def render_swap(info):
    return "SWAP OK CHAIN={0} CLEARED={1} SCORE={2} MOVES={3}".format(
        info["chain"], info["cleared"], info["score"], info["moves"]
    )


def render_undo(info):
    return "UNDO OK MOVES={0} SCORE={1} CLEARED={2}".format(
        info["moves"], info["score"], info["cleared"]
    )


def render_filter(color, positions):
    lines = ["FILTER COLOR={0} COUNT={1}".format(color, len(positions))]
    for x, y, value in positions:
        lines.append("CELL x={0} y={1} c={2}".format(x, y, value))
    return lines


def render_board(registry):
    board = registry.board
    lines = ["BOARD W={0} H={1}".format(board.width, board.height)]
    for y in range(board.height):
        row = [str(board.get(x, y)) for x in range(board.width)]
        lines.append("ROW y={0} {1}".format(y, " ".join(row)))
    lines.append(
        "STATUS ACTIVE={0} MOVES={1} SCORE={2} CLEARED={3} TARGET={4}".format(
            int(registry.active),
            registry.moves_left,
            registry.score,
            registry.cleared,
            registry.target,
        )
    )
    return lines


def render_stats(registry, top):
    if top:
        top_text = ",".join("{0}:{1}".format(color, count) for color, count in top)
    else:
        top_text = "-"
    values = [
        "W={0}".format(registry.board.width),
        "H={0}".format(registry.board.height),
        "GAMES={0}".format(registry.games),
        "ATTEMPTS={0}".format(registry.attempts),
        "VALID={0}".format(registry.valid),
        "INVALID={0}".format(registry.invalid),
        "UNDOS={0}".format(registry.undos),
        "SCORE={0}".format(registry.score),
        "CLEARED={0}".format(registry.cleared),
        "MOVES={0}".format(registry.moves_left),
        "TARGET={0}".format(registry.target),
        "MAX_CHAIN={0}".format(registry.max_chain),
        "PROGRESS_BPS={0}".format(progress_bps(registry.cleared, registry.target)),
        "TOP={0}".format(top_text),
    ]
    return "STATS " + " ".join(values)
