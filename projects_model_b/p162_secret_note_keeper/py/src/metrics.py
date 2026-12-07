"""Integer statistical rollups and canonical output formatters."""

from domain import Note, cipher_body, cipher_checksum


def summary(notes):
    """Compute count/mean/median/min/max for a non-empty note list."""
    values = sorted(note.priority for note in notes)
    count = len(values)
    total = 0
    for value in values:
        total += value
    if count % 2 == 1:
        median = values[count // 2]
    else:
        median = (values[count // 2 - 1] + values[count // 2]) // 2
    low = values[0]
    high = values[-1]
    return (count, total // count, median, low, high, high - low)


def render_stats(notes):
    """One-line deterministic report statistics, with zeroes for empty input."""
    if not notes:
        return "STATS count=0 avg=0 median=0 min=0 max=0 spread=0"
    count, mean, median, low, high, spread = summary(notes)
    return (f"STATS count={count} avg={mean} median={median} "
            f"min={low} max={high} spread={spread}")


def render_note(note):
    """Full SHOW record including encrypted payload integrity metadata."""
    text = cipher_body(note.body)
    checksum = cipher_checksum(note.body)
    return (f"NOTE id={note.id} notebook={note.notebook} title={note.title} "
            f"priority={note.priority} rev={note.rev} body={text} checksum={checksum}")


def render_list_note(note):
    """Compact FIND record without exposing note contents."""
    return (f"NOTE id={note.id} notebook={note.notebook} title={note.title} "
            f"priority={note.priority} rev={note.rev}")


def render_rank(rank, note):
    """Leaderboard row used by REPORT."""
    return f"RANK rank={rank} id={note.id} priority={note.priority} title={note.title}"


def build_report(notes, shown):
    """Combine stats and the first ranked rows into printable lines."""
    lines = [render_stats(notes)]
    if not notes:
        lines.append("NONE count=0")
        return lines
    for index, note in enumerate(shown, start=1):
        lines.append(render_rank(index, note))
    return lines
