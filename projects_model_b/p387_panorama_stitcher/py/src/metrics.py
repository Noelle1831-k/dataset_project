"""Statistical rollups and canonical report formatters."""

from domain import floor_div
from lexer import valid_tag
import search


def mean_int(values):
    """Floor mean of an integer list; zero for an empty list."""
    if not values:
        return 0
    return floor_div(sum(values), len(values))


def median_int(values):
    """Lower-middle median using exact floor arithmetic."""
    if not values:
        return 0
    ordered = sorted(values)
    size = len(ordered)
    middle = size // 2
    if size % 2 == 1:
        return ordered[middle]
    return floor_div(ordered[middle - 1] + ordered[middle], 2)


def frame_stats(frames):
    """`(min, max, mean, median, mean_tint, min_overlap)` for frames."""
    if not frames:
        return (0, 0, 0, 0, 0, 0)
    exposures = [frame.exposure for frame in frames]
    mean_tint = floor_div(sum(frame.tint for frame in frames), len(frames))
    min_overlap = min(frame.overlap for frame in frames)
    return (min(exposures), max(exposures), mean_int(exposures),
            median_int(exposures), mean_tint, min_overlap)


def report_frames(registry):
    """Exposure statistics line for the frame registry."""
    stats = frame_stats(registry.frames_list())
    line = ("OK REPORT scope=frames count=%d min_exposure=%d max_exposure=%d "
            "mean_exposure=%d median_exposure=%d mean_tint=%d min_overlap=%d")
    return None, [line % ((registry.frame_count(),) + stats)]


def report_projects(registry):
    """Aggregate leaderboard line over retained plans."""
    projects = registry.projects_list()
    total_pixels = 0
    total_quality = 0
    for project in projects:
        total_pixels += project.pixels
        total_quality += project.quality
    count = len(projects)
    best = search.best_project(projects)
    best_pid = "-" if best is None else best.pid
    best_quality = 0 if best is None else best.quality
    mean_quality = 0 if count == 0 else total_quality // count
    line = ("OK REPORT scope=projects count=%d best=%s best_quality=%d "
            "mean_quality=%d total_pixels=%d")
    return None, [line % (count, best_pid, best_quality, mean_quality, total_pixels)]


def report_project(registry, pid):
    """Detailed plan report with its leaderboard position."""
    project = registry.get_project(pid)
    if project is None:
        return "NOT_FOUND", []
    rank = search.rank_of(registry.projects_list(), pid)
    line = ("OK REPORT project=%s band=%s frames=%d width=%d height=%d "
            "pixels=%d quality=%d grade=%s rank=%d")
    return None, [line % (project.pid, project.band, len(project.frame_ids),
                          project.width, project.height, project.pixels,
                          project.quality, project.grade, rank)]


def report(args, registry):
    """Validate REPORT arguments and dispatch by scope."""
    if any(key not in ("scope", "project") for key in args):
        return "ARG", []
    if "project" in args:
        if "scope" in args:
            return "ARG", []
        pid = args["project"]
        if not valid_tag(pid):
            return "ARG", []
        return report_project(registry, pid)
    scope = args.get("scope", "frames").lower()
    if scope == "frames":
        return report_frames(registry)
    if scope == "projects":
        return report_projects(registry)
    return "ARG", []
