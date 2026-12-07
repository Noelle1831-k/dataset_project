"""Predicate filtering, inclusive range scans and multi-key ranked surveys."""

from domain import DEC_MAX, DEC_MIN, MAG_MAX, MAG_MIN
from lexer import LexError, decode_int, decode_kind, parse_pairs

FILTER_KEYS = ("kind", "maglo", "maghi", "declo", "dechi", "sort", "limit")
SORT_KEYS = ("mag", "ra", "id", "name")
TOP_METRICS = ("bright", "dim", "north", "south")
LIMIT_MAX = 400
TOP_MAX = 50


def filter_key(ent, mode):
    """Ascending multi-key sort tuple; the identifier is always the last key."""
    if mode == "id":
        return (ent.oid,)
    if mode == "name":
        return (ent.name, ent.oid)
    if mode == "ra":
        return (ent.ra, ent.oid)
    return (ent.mag, ent.oid)


def rank_key(ent, metric):
    """Ranking tuple for the four survey metrics."""
    if metric == "bright":
        return (ent.mag, ent.oid)
    if metric == "dim":
        return (-ent.mag, ent.oid)
    if metric == "north":
        return (-ent.dec, ent.oid)
    return (ent.dec, ent.oid)


class FilterService:
    """Inclusive predicate scan with deterministic ordering."""

    def __init__(self, registry):
        self.registry = registry

    def run(self, tokens):
        """Return OK/ROW/END lines for one FILTER command."""
        pairs = parse_pairs(tokens, FILTER_KEYS)
        kind = None
        if "kind" in pairs:
            kind = decode_kind(pairs["kind"])
        maglo = decode_int(pairs["maglo"], MAG_MIN, MAG_MAX) if "maglo" in pairs else MAG_MIN
        maghi = decode_int(pairs["maghi"], MAG_MIN, MAG_MAX) if "maghi" in pairs else MAG_MAX
        declo = decode_int(pairs["declo"], DEC_MIN, DEC_MAX) if "declo" in pairs else DEC_MIN
        dechi = decode_int(pairs["dechi"], DEC_MIN, DEC_MAX) if "dechi" in pairs else DEC_MAX
        mode = pairs.get("sort", "mag")
        if mode not in SORT_KEYS:
            raise LexError("ARG")
        limit = decode_int(pairs["limit"], 1, LIMIT_MAX) if "limit" in pairs else LIMIT_MAX
        if maglo < MAG_MIN or maglo > MAG_MAX:
            raise LexError("RANGE")
        if maghi < maglo or declo > dechi:
            raise LexError("RANGE")
        hits = []
        for ent in self.registry.all_entities():
            if kind is not None and ent.kind != kind:
                continue
            if ent.mag < maglo or ent.mag > maghi:
                continue
            if ent.dec < declo or ent.dec > dechi:
                continue
            hits.append(ent)
        hits.sort(key=lambda ent: filter_key(ent, mode))
        shown = hits[:limit]
        lines = ["OK FILTER matched=%d shown=%d" % (len(hits), len(shown))]
        for ent in shown:
            lines.append("ROW id=%s name=%s kind=%s ra=%d dec=%d mag=%d"
                         % (ent.oid, ent.name, ent.kind, ent.ra, ent.dec, ent.mag))
        lines.append("END FILTER")
        return lines


class TopService:
    """Top-K survey over the live catalog."""

    def __init__(self, registry):
        self.registry = registry

    def run(self, tokens):
        """Return OK/RANK/END lines for one TOP command."""
        pairs = parse_pairs(tokens, ("n", "metric"))
        for key in ("n", "metric"):
            if key not in pairs:
                raise LexError("ARG")
        count = decode_int(pairs["n"], 1, TOP_MAX)
        metric = pairs["metric"]
        if metric not in TOP_METRICS:
            raise LexError("ARG")
        if self.registry.size() == 0:
            raise LexError("EMPTY")
        ranked = sorted(self.registry.all_entities(),
                        key=lambda ent: rank_key(ent, metric))
        shown = ranked[:count]
        lines = ["OK TOP n=%d shown=%d" % (count, len(shown))]
        for pos in range(len(shown)):
            ent = shown[pos]
            lines.append("RANK pos=%d id=%s mag=%d" % (pos + 1, ent.oid, ent.mag))
        lines.append("END TOP")
        return lines
