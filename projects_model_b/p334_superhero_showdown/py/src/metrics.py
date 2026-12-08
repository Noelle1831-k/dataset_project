"""Integer statistical rollups and the canonical response formatters."""


def summarize(damages):
    """Compute count/total/mean/lower-median/p90/max over strike damages."""
    stats = {"count": 0, "total": 0, "mean": 0, "median": 0, "p90": 0, "max": 0}
    if not damages:
        return stats
    ordered = sorted(damages)
    count = len(ordered)
    total = 0
    for value in ordered:
        total += value
    stats["count"] = count
    stats["total"] = total
    stats["mean"] = total // count
    stats["median"] = ordered[(count - 1) // 2]
    stats["p90"] = ordered[(9 * (count - 1)) // 10]
    stats["max"] = ordered[count - 1]
    return stats


def report_line(registry, journal):
    """Render the global aggregate report over all recorded strikes."""
    stats = summarize(journal.damages)
    return ("OK REPORT heroes=%d villains=%d strikes=%d damage=%d mean=%d median=%d p90=%d defeated=%d"
            % (registry.hero_count(), registry.villain_count(), stats["count"], stats["total"],
               stats["mean"], stats["median"], stats["p90"], registry.defeated_count()))


def villain_line(villain):
    """Render the single-target villain inspection report."""
    return ("OK REPORT vid=%s hp=%d armor=%d threat=%d strikes=%d damage=%d defeated=%d"
            % (villain.vid, villain.hp, villain.armor, villain.threat, villain.strikes,
               villain.total_damage, 1 if villain.defeated() else 0))


def leaderboard_lines(heroes):
    """Render the header plus one canonical RANK row per hero."""
    lines = ["OK LEADERBOARD n=%d" % len(heroes)]
    rank = 1
    for hero in heroes:
        lines.append("RANK rank=%d hid=%s name=%s damage=%d strikes=%d energy=%d"
                     % (rank, hero.hid, hero.name, hero.total_damage, hero.strikes, hero.energy))
        rank += 1
    return lines
