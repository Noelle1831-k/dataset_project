"""Statistical summaries and canonical output formatting."""


def summary_lines(registry):
    """Count all board states and activity totals."""
    counts = {"pending": 0, "solved": 0, "aligned": 0, "twisted": 0, "misplaced": 0}
    hints = moves = turns = score = placed = 0
    for piece in registry.pieces.values():
        counts[piece.state()] += 1
        placed += 1 if piece.slot > 0 else 0
        hints += piece.hints
        moves += piece.moves
        turns += piece.turns
        score += piece.score()
    return [
        "SUMMARY "
        f"pieces={len(registry.pieces)} placed={placed} solved={counts['solved']} "
        f"aligned={counts['aligned']} twisted={counts['twisted']} "
        f"misplaced={counts['misplaced']} hints={hints} moves={moves} "
        f"turns={turns} score={score}"
    ]


def piece_line(piece):
    """Format one piece with target and live placement fields."""
    return (
        f"PIECE id={piece.id} cat={piece.cat} target_slot={piece.target_slot} "
        f"target_rot={piece.target_rot} slot={piece.slot} rot={piece.rot} "
        f"state={piece.state()} fit={piece.fit()} hints={piece.hints} "
        f"moves={piece.moves} turns={piece.turns} score={piece.score()}"
    )


def rank_line(index, row):
    """Format a leaderboard row with basis-point completion."""
    completion = (row["solved"] * 10000) // row["pieces"]
    return (
        f"RANK pos={index} cat={row['cat']} pieces={row['pieces']} "
        f"solved={row['solved']} score={row['score']} completion={completion}"
    )
