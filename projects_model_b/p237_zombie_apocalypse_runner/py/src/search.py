"""Predicate filtering, multi-key ordering and top-K leaderboards."""


def matches(runner, args):
    """Apply every supplied predicate; absent keys are ignored."""
    if "class" in args and runner.archetype != args["class"]:
        return False
    if "status" in args and runner.status != args["status"]:
        return False
    if "min_dist" in args and runner.distance < args["min_dist"]:
        return False
    if "min_score" in args and runner.score < args["min_score"]:
        return False
    return True


def rank_key(runner):
    """Score desc, distance desc, kills desc, then id asc."""
    return (-runner.score, -runner.distance, -runner.kills, runner.rid)


def filter_runners(runners, args):
    """Distance-first listing of matching runners, optionally truncated."""
    hits = [runner for runner in runners if matches(runner, args)]
    hits.sort(key=lambda runner: (-runner.distance, -runner.score, runner.rid))
    top = args.get("top")
    if top is not None:
        hits = hits[:top]
    return hits


def leaderboard(runners, top):
    """Best survivors under the canonical multi-key ranking."""
    ordered = sorted(runners, key=rank_key)
    return ordered[:top]
