"""Deterministic statistical rollups and canonical output formatting."""

from dataclasses import dataclass

from domain import STATUS_READ, STATUS_READING, entry_pct, status_name


@dataclass(frozen=True)
class UserStats:
    """Aggregate reading statistics for one profile."""
    books: int
    read: int
    reading: int
    want: int
    pages: int
    total: int
    pct: int
    goal_pct: int
    mean: int
    median: int
    score: int


def user_stats(repository, user):
    """Compute counts, floor averages, exact median and score."""
    profile = repository.get_profile(user)
    entries = repository.entries_for(user)
    pages = sum(entry.pages for entry in entries)
    total = sum(entry.total for entry in entries)
    read = sum(1 for entry in entries if entry.status == STATUS_READ)
    reading = sum(1 for entry in entries if entry.status == STATUS_READING)
    want = sum(1 for entry in entries if entry.status != STATUS_READ and
               entry.status != STATUS_READING)
    pct = (pages * 100) // total if total > 0 else 0
    goal_pct = (pages * 100) // profile.goal
    mean = pages // len(entries) if entries else 0
    ordered = sorted(entry.pages for entry in entries)
    if not ordered:
        median = 0
    elif len(ordered) % 2 == 1:
        median = ordered[len(ordered) // 2]
    else:
        middle = len(ordered) // 2
        median = (ordered[middle - 1] + ordered[middle]) // 2
    score = pages * 100 + read * 20 + goal_pct
    return UserStats(len(entries), read, reading, want, pages, total, pct,
                     goal_pct, mean, median, score)


def render_user(user, stats):
    """Render a single canonical user report row."""
    return (f"OK REPORT user={user} books={stats.books} read={stats.read} "
            f"reading={stats.reading} want={stats.want} pages={stats.pages} "
            f"total={stats.total} pct={stats.pct} goal_pct={stats.goal_pct} "
            f"mean={stats.mean} median={stats.median} score={stats.score}")


def render_row(entry):
    """Render one filtered reading-list row."""
    return (f"ROW book={entry.book} title={entry.title} state={status_name(entry.status)} "
            f"progress={entry.pages}/{entry.total} pct={entry_pct(entry)}")


def render_rank(rank, profile, stats):
    """Render one leaderboard position."""
    return (f"RANK rank={rank} user={profile.user} books={stats.books} pages={stats.pages} "
            f"read={stats.read} score={stats.score}")
