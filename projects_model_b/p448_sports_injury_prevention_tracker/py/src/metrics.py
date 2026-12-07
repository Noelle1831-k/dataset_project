"""Integer statistical rollups and canonical output formatting."""
from domain import status_for


def summarize(episodes):
    """Count statuses and calculate floor-average severity and median days."""
    total = 0
    open_count = 0
    rehab_count = 0
    cleared_count = 0
    severity_total = 0
    days = []
    for episode in episodes:
        total += 1
        severity_total += episode.severity
        days.append(episode.days)
        status = status_for(episode.progress)
        if status == "open":
            open_count += 1
        elif status == "rehab":
            rehab_count += 1
        else:
            cleared_count += 1
    if total == 0:
        average = 0
        median = 0
    else:
        average = severity_total // total
        days.sort()
        middle = total // 2
        if total % 2 == 1:
            median = days[middle]
        else:
            median = (days[middle - 1] + days[middle]) // 2
    return {
        "total": total,
        "open": open_count,
        "rehab": rehab_count,
        "cleared": cleared_count,
        "avg_severity": average,
        "median_days": median,
    }


def format_episode(episode):
    """Render one episode using fixed field order."""
    return ("EP " + episode.episode_id + " athlete=" + episode.athlete_id +
            " injury=" + episode.injury + " severity=" + str(episode.severity) +
            " days=" + str(episode.days) + " status=" + status_for(episode.progress) +
            " progress=" + str(episode.progress))


def format_rank(rank, athlete_id, score, stats):
    """Render one leaderboard row."""
    return ("RANK " + str(rank) + " " + athlete_id + " score=" + str(score) +
            " open=" + str(stats["open"]) + " rehab=" + str(stats["rehab"]) +
            " cleared=" + str(stats["cleared"]))
