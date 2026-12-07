"""Predicate scanning, deterministic sorting, and top-track ranking."""

from dataclasses import dataclass
from functools import cmp_to_key

from domain import MAX_CONF


@dataclass
class FilterSpec:
    """Normalized filter and ordering choices for one scan."""

    track_id: object = None
    lang: object = None
    color: object = None
    min_conf: int = 0
    max_conf: int = MAX_CONF
    min_duration: int = 0
    sort_key: str = "conf"
    order: str = "desc"
    limit: int = 1000


def _primary(track, cue, sort_key):
    if sort_key == "conf":
        return cue.confidence
    if sort_key == "start":
        return cue.start_ms
    if sort_key == "end":
        return cue.end_ms
    return track.track_id


def _compare(left, right, spec):
    lt, lc = left
    rt, rc = right
    lv = _primary(lt, lc, spec.sort_key)
    rv = _primary(rt, rc, spec.sort_key)
    if lv != rv:
        if spec.order == "asc":
            return -1 if lv < rv else 1
        return -1 if lv > rv else 1
    if lt.track_id != rt.track_id:
        return -1 if lt.track_id < rt.track_id else 1
    if lc.start_ms != rc.start_ms:
        return -1 if lc.start_ms < rc.start_ms else 1
    if lc.end_ms != rc.end_ms:
        return -1 if lc.end_ms < rc.end_ms else 1
    return 0


def select_cues(registry, spec):
    """Return matched count and the sorted, limited (track, cue) pairs."""
    matched = []
    for track, cue in registry.all_cues():
        if spec.track_id is not None and track.track_id != spec.track_id:
            continue
        if spec.lang is not None and track.lang != spec.lang:
            continue
        if spec.color is not None and cue.color != spec.color:
            continue
        if cue.confidence < spec.min_conf or cue.confidence > spec.max_conf:
            continue
        if cue.duration() < spec.min_duration:
            continue
        matched.append((track, cue))
    matched.sort(key=cmp_to_key(lambda a, b: _compare(a, b, spec)))
    return len(matched), matched[: spec.limit]


def rank_tracks(registry, top):
    """Rank non-empty tracks by average confidence, count, then id."""
    ranked = [track for track in registry.all_tracks() if track.cue_count() > 0]
    ranked.sort(key=lambda t: (-t.average_conf(), -t.cue_count(), t.track_id))
    return ranked[:top]
