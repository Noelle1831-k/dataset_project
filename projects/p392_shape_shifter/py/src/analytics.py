from query import coverage_counts, target_total
from ranking import rank_pieces


def compute_stats(game):
    counts = coverage_counts(game)
    target = counts["target"]
    if target > 0:
        completion_bps = counts["covered"] * 10000 // target
    else:
        completion_bps = 0
    score = counts["covered"] * 100 - counts["off"] * 30 + counts["placed"] * 5
    return {
        "target": target,
        "covered": counts["covered"],
        "off": counts["off"],
        "area": counts["area"],
        "placed": counts["placed"],
        "completion_bps": completion_bps,
        "score": score,
    }


def stats_lines(game):
    stats = compute_stats(game)
    lines = ["STATS placed=%d target=%d covered=%d off=%d area=%d completion_bps=%d score=%d" % (
        stats["placed"], stats["target"], stats["covered"], stats["off"],
        stats["area"], stats["completion_bps"], stats["score"])]
    ranked = rank_pieces(game, 5)
    if not ranked:
        lines.append("TOP none")
    else:
        for item in ranked:
            lines.append("TOP id=%d score=%d hit=%d off=%d" % (
                item["id"], item["score"], item["hit"], item["off"]))
    return lines


def completion_label(game):
    stats = compute_stats(game)
    if stats["target"] == 0:
        return "EMPTY_TARGET"
    if stats["covered"] == stats["target"] and stats["off"] == 0:
        return "COMPLETE"
    if stats["completion_bps"] >= 7500:
        return "NEAR"
    return "PARTIAL"
