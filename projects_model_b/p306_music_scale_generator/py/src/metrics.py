"""Exact integer statistics and canonical output renderers."""
from typing import Dict, List

from domain import ScaleEntity, entity_notes, entity_score, entity_span, intervals, root_name


def summarize(entities: List[ScaleEntity]) -> Dict[str, int]:
    """Compute floor mean, lower median, p90 and a simple outlier count."""
    spans = sorted(entity_span(entity) for entity in entities)
    count = len(spans)
    if count == 0:
        return {"count": 0, "mean": 0, "median": 0, "p90": 0, "outliers": 0}
    total = 0
    for value in spans:
        total += value
    mean = total // count
    median = spans[(count - 1) // 2]
    percentile_index = (90 * count + 99) // 100 - 1
    percentile_index = max(0, min(count - 1, percentile_index))
    p90 = spans[percentile_index]
    outliers = 0
    for value in spans:
        if abs(value - mean) > 3:
            outliers += 1
    return {"count": count, "mean": mean, "median": median, "p90": p90, "outliers": outliers}


def scale_row(entity: ScaleEntity) -> str:
    """Render one compact filter row."""
    return ("SCALE id={} root={} scale={} notes={} span={} tempo={} shift={}".
            format(entity.id, root_name(entity.root), entity.scale,
                   len(entity_notes(entity)), entity_span(entity), entity.tempo, entity.shift))


def render_created(report: Dict[str, object]) -> List[str]:
    """Render a CREATE acknowledgement."""
    entity = report["entity"]
    return ["OK CREATED id={} root={} scale={} notes={} span={} tempo={}".format(
        entity.id, root_name(entity.root), entity.scale,
        len(entity_notes(entity)), entity_span(entity), entity.tempo)]


def render_transposed(report: Dict[str, object]) -> List[str]:
    """Render a transpose acknowledgement."""
    entity = report["entity"]
    return ["OK TRANSPOSED id={} root={} by={} shift={} span={}".format(
        entity.id, root_name(entity.root), report["by"], entity.shift, entity_span(entity))]


def render_removed(report: Dict[str, object]) -> List[str]:
    """Render a remove acknowledgement."""
    entity = report["entity"]
    return ["OK REMOVED id={} remaining={}".format(entity.id, report["remaining"])]


def render_rollback(report: Dict[str, object]) -> List[str]:
    """Render a rollback acknowledgement."""
    return ["OK ROLLBACK steps={} entities={}".format(report["steps"], report["entity_count"])]


def render_filter(entities: List[ScaleEntity]) -> List[str]:
    """Render the match header followed by stable ID-ordered rows."""
    lines = ["OK FILTER count={}".format(len(entities))]
    for entity in entities:
        lines.append(scale_row(entity))
    return lines


def render_leaderboard(matches: List[ScaleEntity], top: List[ScaleEntity], limit: int) -> List[str]:
    """Render ranked rows and an aggregate summary."""
    stats = summarize(matches)
    lines = ["OK LEADERBOARD count={} limit={}".format(stats["count"], limit)]
    for position, entity in enumerate(top, 1):
        lines.append("RANK position={} id={} score={} span={} notes={} tempo={}".format(
            position, entity.id, entity_score(entity), entity_span(entity),
            len(intervals(entity.scale)), entity.tempo))
    lines.append("SUMMARY count={} mean_span={} median_span={} p90_span={} outliers={}".format(
        stats["count"], stats["mean"], stats["median"], stats["p90"], stats["outliers"]));
    return lines


def render_inspect(entity: ScaleEntity) -> List[str]:
    """Render a full scale report with generated notes and statistics."""
    notes = entity_notes(entity)
    stats = summarize([entity])
    values = ",".join(str(note) for note in notes)
    return ["OK INSPECT id={}".format(entity.id),
            "ROOT note={} pitch={} scale={} tempo={}".format(
                root_name(entity.root), entity.root, entity.scale, entity.tempo),
            "NOTES count={} span={} values={}".format(len(notes), entity_span(entity), values),
            "PROFILE shift={} score={}".format(entity.shift, entity_score(entity)),
            "STATS mean={} median={} p90={} outliers={}".format(
                stats["mean"], stats["median"], stats["p90"], stats["outliers"])]
