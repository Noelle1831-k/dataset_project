"""Predicate filtering, multi-key ordering and profile query rendering."""
from lexer import ParseError, require, decode_user, range_int
from domain import encode_hhmm, duration_minutes, score_for, advice_for

def ordered_users(repo, sort_key, descending):
    """Sort profiles deterministically; identifiers remain the final tie-break."""
    users = list(repo.users.values())
    if sort_key == "user":
        return sorted(users, key=lambda user: user.uid, reverse=descending)
    extract = {
        "score": score_for,
        "quality": lambda user: user.quality,
        "duration": lambda user: duration_minutes(user.bed, user.wake),
    }[sort_key]
    if descending:
        return sorted(users, key=lambda user: (-extract(user), user.uid))
    return sorted(users, key=lambda user: (extract(user), user.uid))

def query_user(repo, uid):
    """Render one detailed profile line."""
    user = repo.get_user(uid)
    if user is None:
        raise ParseError("ERR NOT_FOUND")
    duration = duration_minutes(user.bed, user.wake)
    return (f"USER user={uid} bed={encode_hhmm(user.bed)} wake={encode_hhmm(user.wake)} "
            f"goal={user.goal} logs={user.logs} score={score_for(user)} duration={duration} "
            f"quality={user.quality} caffeine={user.caffeine} exercise={user.exercise} "
            f"advice={advice_for(user)}")

def handle_query(repo, pairs):
    """Execute a detail lookup or a filtered leaderboard query."""
    require(pairs, (), {"user", "scope", "sort", "order", "limit", "min_quality", "max_caffeine"})
    if "user" in pairs:
        if "scope" in pairs or len(pairs) != 1:
            raise ParseError("ERR SYNTAX")
        return [query_user(repo, decode_user(pairs["user"]))]
    if pairs.get("scope") != "all":
        raise ParseError("ERR SYNTAX")
    sort_key = pairs.get("sort", "score")
    order = pairs.get("order", "desc")
    if sort_key not in ("score", "quality", "duration", "user") or order not in ("asc", "desc"):
        raise ParseError("ERR FIELD")
    limit = range_int(pairs.get("limit", "10"), 1, 50)
    min_q = range_int(pairs.get("min_quality", "0"), 0, 100)
    max_c = range_int(pairs.get("max_caffeine", "10"), 0, 10)
    selected = [user for user in repo.users.values()
                if user.quality >= min_q and user.caffeine <= max_c]
    if not selected:
        raise ParseError("ERR EMPTY")
    ranked = ordered_users(type("View", (), {"users": {u.uid: u for u in selected}})(),
                           sort_key, order == "desc")[:limit]
    lines = [f"QUERY count={len(ranked)}"]
    for index, user in enumerate(ranked, 1):
        duration = duration_minutes(user.bed, user.wake)
        lines.append(f"RANK {index} user={user.uid} score={score_for(user)} "
                     f"quality={user.quality} duration={duration}")
    return lines
