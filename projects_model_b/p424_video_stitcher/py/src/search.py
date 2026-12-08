"""Predicate queries, deterministic sorting, top-K ranking and statistics."""
import metrics
from lexer import bounded

def query(repo, args):
    """Dispatch the three QUERY modes after validating their key sets."""
    mode = args.get("mode")
    if mode == "filter":
        return _filter(repo, args)
    if mode == "rank":
        return _rank(repo, args)
    if mode == "stats":
        return _stats(repo, args)
    return "ERR ARG"

def _filter(repo, args):
    allowed = {"mode", "min_duration", "max_duration", "fps", "min_quality",
               "max_quality", "sort", "order", "limit"}
    if not args.only(allowed):
        return "ERR SYNTAX"
    low = bounded(args.get("min_duration"), 0, 600000) if args.has("min_duration") else 0
    high = bounded(args.get("max_duration"), 0, 600000) if args.has("max_duration") else 600000
    minq = bounded(args.get("min_quality"), 0, 1000) if args.has("min_quality") else 0
    maxq = bounded(args.get("max_quality"), 0, 1000) if args.has("max_quality") else 1000
    fps = bounded(args.get("fps"), 1, 240) if args.has("fps") else None
    limit = bounded(args.get("limit"), 1, 100) if args.has("limit") else 20
    if None in (low, high, minq, maxq, limit) or low > high or minq > maxq:
        return "ERR ARG"
    sort = args.get("sort", "id")
    order = args.get("order", "asc")
    if sort not in ("id", "duration", "fps", "quality") or order not in ("asc", "desc"):
        return "ERR ARG"
    clips = [clip for clip in repo.clips.values()
             if low <= clip.duration <= high and minq <= clip.quality <= maxq
             and (fps is None or clip.fps == fps)]
    clips.sort(key=lambda clip: clip.id)
    if sort != "id":
        clips.sort(key=lambda clip: getattr(clip, sort), reverse=order == "desc")
    elif order == "desc":
        clips.sort(key=lambda clip: clip.id, reverse=True)
    clips = clips[:limit]
    lines = ["OK QUERY mode=filter count=%d" % len(clips)]
    lines.extend(metrics.render_clip(clip) for clip in clips)
    return "\n".join(lines)

def _rank(repo, args):
    if not args.only({"mode", "metric", "limit"}) or not args.has("metric"):
        return "ERR SYNTAX"
    metric = args.get("metric")
    if metric not in ("total", "smooth", "clips"):
        return "ERR ARG"
    limit = bounded(args.get("limit"), 1, 100) if args.has("limit") else 10
    if limit is None or limit < 1:
        return "ERR ARG"
    scores = []
    for project in repo.projects.values():
        value = project.total if metric == "total" else (
            project.smooth if metric == "smooth" else len(project.clip_ids))
        scores.append((project.id, value))
    scores.sort(key=lambda item: item[0])
    scores.sort(key=lambda item: item[1], reverse=True)
    lines = ["OK QUERY mode=rank metric=%s count=%d" % (metric, min(limit, len(scores)))]
    for index, (pid, value) in enumerate(scores[:limit], 1):
        lines.append(metrics.render_rank(index, pid, value))
    return "\n".join(lines)

def _stats(repo, args):
    if not args.only({"mode", "scope", "metric"}):
        return "ERR SYNTAX"
    scope = args.get("scope", "clips")
    metric = args.get("metric", "duration")
    if scope == "clips" and metric in ("duration", "quality"):
        values = [getattr(clip, metric) for clip in repo.clips.values()]
    elif scope == "projects" and metric in ("total", "smooth"):
        values = [getattr(project, metric) for project in repo.projects.values()]
    else:
        return "ERR ARG"
    report = metrics.summarize(values)
    return metrics.render_stats(scope, metric, report)
