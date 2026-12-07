"""Integer statistical rollups and report rendering."""

from domain import GRADES
from search import top_entries


def percentile90(scores):
    """Nearest-rank p90 using integer indexing on ascending scores."""
    if not scores:
        return 0
    ordered = sorted(scores)
    index = (9 * len(ordered) + 9) // 10 - 1
    return ordered[max(0, index)]


def summarize(entries):
    total = 0
    scores = []
    vaults = set()
    for entry in entries:
        total += entry.strength
        scores.append(entry.strength)
        vaults.add(entry.vault)
    count = len(scores)
    mean = total // count if count else 0
    ordered = sorted(scores)
    if not count:
        median = 0
    elif count % 2 == 1:
        median = ordered[count // 2]
    else:
        median = (ordered[count // 2 - 1] + ordered[count // 2]) // 2
    result = {
        "total": count,
        "vaults": len(vaults),
        "mean": mean,
        "median": median,
        "p90": percentile90(scores),
    }
    for grade in GRADES:
        result[grade.lower()] = 0
    for entry in entries:
        result[entry.grade.lower()] += 1
    return result


def render_report(entries, top_count):
    stats = summarize(entries)
    header = ("REPORT total=%d vaults=%d mean=%d median=%d p90=%d "
              "strong=%d good=%d fair=%d weak=%d critical=%d"
              % (stats["total"], stats["vaults"], stats["mean"],
                 stats["median"], stats["p90"], stats["strong"],
                 stats["good"], stats["fair"], stats["weak"],
                 stats["critical"]))
    lines = [header]
    ranked = top_entries(entries, top_count)
    if not ranked:
        lines.append("TOP NONE")
    else:
        for entry in ranked:
            lines.append("TOP id=%s strength=%d grade=%s"
                         % (entry.ident, entry.strength, entry.grade))
    return lines
