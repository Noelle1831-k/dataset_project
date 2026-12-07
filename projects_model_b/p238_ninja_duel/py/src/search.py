"""Predicate filtering, multi-key ordering and top-K leaderboards."""
from typing import Dict, List, Optional

from domain import STATUSES, STYLES, Ninja
from lexer import LexError, decode_choice, decode_int, require_pairs
from registry import Registry

FILTER_KEYS = ("style", "status", "min_hp", "max_hp", "min_atk", "sort", "order", "top")
SORT_KEYS = ("id", "hp", "atk", "def", "spd", "wins", "score")
BOARD_METRICS = ("score", "wins", "hp")


def metric_value(ninja: Ninja, metric: str) -> int:
    if metric == "score":
        return ninja.score()
    if metric == "wins":
        return ninja.wins
    if metric == "hp":
        return ninja.hp
    if metric == "atk":
        return ninja.atk
    if metric == "def":
        return ninja.dfn
    if metric == "spd":
        return ninja.spd
    return 0


def _filter_spec(tokens: Dict[str, str]) -> dict:
    require_pairs(tokens, FILTER_KEYS, ())
    spec = {"style": None, "status": None, "min_hp": 0, "max_hp": 9999,
            "min_atk": 0, "sort": "id", "order": "asc", "top": 0}
    if "style" in tokens:
        spec["style"] = decode_choice(tokens["style"], STYLES)
    if "status" in tokens:
        spec["status"] = decode_choice(tokens["status"], STATUSES)
    if "min_hp" in tokens:
        spec["min_hp"] = decode_int(tokens["min_hp"], 0, 9999)
    if "max_hp" in tokens:
        spec["max_hp"] = decode_int(tokens["max_hp"], 0, 9999)
    if "min_atk" in tokens:
        spec["min_atk"] = decode_int(tokens["min_atk"], 0, 999)
    if "sort" in tokens:
        spec["sort"] = decode_choice(tokens["sort"], SORT_KEYS)
    if "order" in tokens:
        spec["order"] = decode_choice(tokens["order"], ("asc", "desc"))
    if "top" in tokens:
        spec["top"] = decode_int(tokens["top"], 0, 64)
    if spec["min_hp"] > spec["max_hp"]:
        raise LexError("ARG")
    return spec


def _matches(ninja: Ninja, spec: dict) -> bool:
    if spec["style"] is not None and ninja.style != spec["style"]:
        return False
    if spec["status"] is not None and ninja.status != spec["status"]:
        return False
    if ninja.hp < spec["min_hp"] or ninja.hp > spec["max_hp"]:
        return False
    return ninja.atk >= spec["min_atk"]


def _sort_key(ninja: Ninja, spec: dict):
    if spec["sort"] == "id":
        return (ninja.id, ninja.id)
    value = metric_value(ninja, spec["sort"])
    return (-value, ninja.id) if spec["order"] == "desc" else (value, ninja.id)


def run_filter(registry: Registry, tokens: Dict[str, str]) -> List[str]:
    spec = _filter_spec(tokens)
    matched = [n for n in registry.all() if _matches(n, spec)]
    if spec["sort"] == "id" and spec["order"] == "desc":
        ordered = sorted(matched, key=lambda n: n.id, reverse=True)
    else:
        ordered = sorted(matched, key=_sort_key_factory(spec))
    shown = ordered if spec["top"] == 0 else ordered[:spec["top"]]
    lines = ["FILTER count=%d shown=%d" % (len(matched), len(shown))]
    for n in shown:
        lines.append("MATCH id=%s hp=%d atk=%d def=%d spd=%d style=%s status=%s wins=%d score=%d" %
                     (n.id, n.hp, n.atk, n.dfn, n.spd, n.style, n.status, n.wins, n.score()))
    return lines


def _sort_key_factory(spec: dict):
    return lambda n: _sort_key(n, spec)


def run_board(registry: Registry, tokens: Dict[str, str]) -> List[str]:
    require_pairs(tokens, ("metric", "top"), ())
    metric = decode_choice(tokens["metric"], BOARD_METRICS) if "metric" in tokens else "score"
    top = decode_int(tokens["top"], 1, 64) if "top" in tokens else 3
    ranked = sorted(registry.all(), key=lambda n: (-metric_value(n, metric), n.id))[:top]
    lines = ["BOARD metric=%s count=%d" % (metric, len(ranked))]
    for pos, ninja in enumerate(ranked, 1):
        lines.append("RANK pos=%d id=%s value=%d" % (pos, ninja.id, metric_value(ninja, metric)))
    return lines
