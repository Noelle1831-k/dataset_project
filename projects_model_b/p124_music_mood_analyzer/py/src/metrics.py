"""Statistical rollups (mean, lower median, buckets) and line formatting."""
from domain import DESCRIPTORS, compute_profile
from lexer import read_token, reject_unknown, to_pairs

REPORT_KEYS = {"bucket"}
BUCKET_MODES = {"descriptor", "key"}


def mean_of(values):
    """Non-negative floor mean; empty input yields zero."""
    total = 0
    for value in values:
        total += value
    if len(values) == 0:
        return 0
    return total // len(values)


def median_of(values):
    """Lower median of an integer list; empty input yields zero."""
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def spread_of(values):
    """Highest minus lowest value, zero for empty input."""
    if len(values) == 0:
        return 0
    return max(values) - min(values)


def bucket_report(registry, tokens):
    """Group live tracks by descriptor or key and emit aggregate statistics."""
    pairs = to_pairs(tokens)
    if pairs is None or not reject_unknown(pairs, REPORT_KEYS):
        return ["ERR SYNTAX"]
    mode = read_token(pairs, "bucket", BUCKET_MODES, False)
    if not mode[0]:
        return ["ERR ARG"]
    chosen = mode[1] if "bucket" in pairs else "descriptor"
    groups = {}
    all_scores = []
    for track in registry.sorted_tracks():
        profile = compute_profile(track)
        name = track.key if chosen == "key" else profile["descriptor"]
        scores = groups.setdefault(name, [])
        scores.append(profile["score"])
        all_scores.append(profile["score"])
    lines = []
    names = sorted(groups.keys())
    for name in names:
        scores = groups[name]
        lines.append("BUCKET %s count=%d mean=%d" % (name, len(scores), mean_of(scores)))
    lines.append("TOTAL %d mean=%d median=%d" % (len(all_scores), mean_of(all_scores), median_of(all_scores)))
    lines.append("OK REPORT buckets=%d" % len(names))
    return lines


def render_profile(ident, profile):
    """Format the two-line INSPECT profile payload."""
    payload = "PROFILE descriptor=%s energy=%d calmness=%d happiness=%d valence=%d score=%d"
    return payload % (profile["descriptor"], profile["energy"], profile["calmness"],
                      profile["happiness"], profile["valence"], profile["score"])


def describe(profile):
    """One-word descriptor shortcut used by diagnostics."""
    name = profile["descriptor"]
    return name if name in DESCRIPTORS else "BALANCED"
