"""Filtering, cell-order listing, and query report rendering."""

from parser import CommandError
import ranking


def filtered_clips(store, project, field, low, high):
    """Apply an optional inclusive range predicate to project clips."""
    result = []
    for clip in store.project_clips(project["id"]):
        if field is not None:
            key = "duration_ms" if field == "duration" else "speed_bp"
            if field == "cell":
                key = "cell"
            value = clip[key]
            if value < low or value > high:
                continue
        result.append(clip)
    result.sort(key=lambda clip: (clip["cell"], clip["id"]))
    return result


def query_report(store, pid, field=None, low=0, high=0):
    """Render the project header followed by deterministic clip rows."""
    project = store.project(pid)
    if project is None:
        raise CommandError("NOT_FOUND")
    all_clips = store.project_clips(pid)
    cells = store.cell_count(project)
    coverage = len(all_clips) * 10000 // cells
    lines = [
        "PROJECT %s %d %d %d %d %d"
        % (pid, project["rows"], project["cols"], len(all_clips), len(all_clips), coverage)
    ]
    chosen = filtered_clips(store, project, field, low, high)
    for clip in chosen:
        lines.append(
            "CLIP %s %d %d %d %d"
            % (
                clip["id"],
                clip["cell"],
                clip["duration_ms"],
                clip["speed_bp"],
                ranking.effective_ms(clip),
            )
        )
    lines.append("END %d" % len(chosen))
    return "\n".join(lines)
