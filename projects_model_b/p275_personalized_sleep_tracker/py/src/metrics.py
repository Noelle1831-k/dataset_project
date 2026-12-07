"""Statistical rollups and canonical report formatters."""
from lexer import ParseError, require, decode_user
from domain import duration_minutes, score_for, advice_for

def percentile(sorted_values, percent):
    """Select a nearest-lower percentile by integer indexing."""
    return sorted_values[((len(sorted_values) - 1) * percent) // 100]

def summarize(repo):
    """Calculate cohort mean, median, p90 and outlier count."""
    scores = sorted(score_for(user) for user in repo.users.values())
    if not scores:
        raise ParseError("ERR EMPTY")
    total = sum(scores)
    mean = total // len(scores)
    middle = len(scores) // 2
    median = scores[middle] if len(scores) % 2 else (scores[middle - 1] + scores[middle]) // 2
    outliers = sum(1 for value in scores if abs(value - mean) >= 20)
    return len(scores), total, mean, median, percentile(scores, 90), outliers

def report_user(repo, uid):
    """Render one concise personalized report."""
    user = repo.get_user(uid)
    if user is None:
        raise ParseError("ERR NOT_FOUND")
    return (f"REPORT user={uid} score={score_for(user)} "
            f"duration={duration_minutes(user.bed, user.wake)} "
            f"quality={user.quality} advice={advice_for(user)}")

def handle_report(repo, pairs):
    """Route user and cohort report variants."""
    require(pairs, (), {"user", "scope"})
    if "user" in pairs:
        if "scope" in pairs or len(pairs) != 1:
            raise ParseError("ERR SYNTAX")
        return [report_user(repo, decode_user(pairs["user"]))]
    if pairs.get("scope") != "all":
        raise ParseError("ERR SYNTAX")
    users, total, mean, median, p90, outliers = summarize(repo)
    return [f"REPORT users={users} logs={repo.total_logs()} mean={mean} median={median} "
            f"p90={p90} outliers={outliers}"]
