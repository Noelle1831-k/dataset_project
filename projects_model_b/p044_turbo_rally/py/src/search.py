"""Predicate filtering, multi-key sorting and stage leaderboards."""

from lexer import LexError, decode_int
from domain import STATUSES, WEATHERS


def _optional_int(params, key, low, high):
    if key not in params:
        return None
    return decode_int(params[key], low, high)


def _matches(registry, row, params, have_range):
    car = registry.get(row.id)
    if car is None:
        return False
    if "class" in params and car.klass != params["class"]:
        return False
    if "status" in params and row.status != params["status"]:
        return False
    if "stage" in params and row.stage != decode_int(params["stage"], 1, 12):
        return False
    if "weather" in params and row.weather != params["weather"]:
        return False
    if have_range and row.status != "finished":
        return False
    if "min_time" in params and row.time_ms < decode_int(params["min_time"], 0, 999999):
        return False
    if "max_time" in params and row.time_ms > decode_int(params["max_time"], 0, 999999):
        return False
    return True


def _sort_key(registry, row, sort):
    car = registry.get(row.id)
    rank = 0 if row.status == "finished" else 1
    if sort == "time":
        return (rank, row.time_ms, row.stage, row.id, row.weather)
    if sort == "id":
        return (row.id, row.stage, row.weather)
    if sort == "stage":
        return (row.stage, rank, row.time_ms, row.id)
    return (car.klass, row.id, row.stage, row.weather)


def query(registry, params):
    """Return formatted query output for the requested result subset."""
    allowed = {"class", "status", "stage", "weather", "min_time", "max_time",
               "sort", "order", "limit"}
    for key in params:
        if key not in allowed:
            raise LexError("BAD_KEY")
    if "status" in params and params["status"] not in STATUSES:
        raise LexError("BAD_STATUS")
    if "weather" in params and params["weather"] not in WEATHERS:
        raise LexError("BAD_WEATHER")
    sort = params.get("sort", "time")
    if sort not in {"time", "id", "stage", "class"}:
        raise LexError("BAD_SORT")
    order = params.get("order", "asc")
    if order not in {"asc", "desc"}:
        raise LexError("BAD_ORDER")
    limit = decode_int(params.get("limit", "20"), 1, 100)
    have_range = "min_time" in params or "max_time" in params
    if have_range:
        low = decode_int(params.get("min_time", "0"), 0, 999999)
        high = decode_int(params.get("max_time", "999999"), 0, 999999)
        if low > high:
            raise LexError("BAD_RANGE")
    if "class" in params:
        from domain import CLASSES
        if params["class"] not in CLASSES:
            raise LexError("BAD_CLASS")
    rows = [row for row in registry.results
            if _matches(registry, row, params, have_range)]
    total = len(rows)
    ordered = sorted(rows, key=lambda row: _sort_key(registry, row, sort))
    if order == "desc":
        ordered.reverse()
    lines = ["RESULT count=%d total=%d" % (min(total, limit), total)]
    for row in ordered[:limit]:
        car = registry.get(row.id)
        lines.append("ROW id=%s class=%s stage=%d weather=%s status=%s "
                     "time_ms=%d wear=%d"
                     % (row.id, car.klass, row.stage, row.weather,
                        row.status, row.time_ms, row.wear))
    return lines


def leaderboard(registry, params):
    """Rank each vehicle by its best finished result on one stage."""
    allowed = {"stage", "class", "weather", "limit"}
    for key in params:
        if key not in allowed:
            raise LexError("BAD_KEY")
    if "stage" not in params:
        raise LexError("SYNTAX")
    stage = decode_int(params["stage"], 1, 12)
    limit = decode_int(params.get("limit", "10"), 1, 100)
    if "weather" in params and params["weather"] not in WEATHERS:
        raise LexError("BAD_WEATHER")
    best = {}
    for row in registry.results:
        if row.stage != stage or row.status != "finished":
            continue
        car = registry.get(row.id)
        if "class" in params and car.klass != params["class"]:
            continue
        if "weather" in params and row.weather != params["weather"]:
            continue
        if row.id not in best or row.time_ms < best[row.id]:
            best[row.id] = row.time_ms
    entries = [(value, ident) for ident, value in best.items()]
    entries.sort()
    lines = ["LEADERBOARD stage=%d entries=%d" % (stage, len(entries))]
    for index, (value, ident) in enumerate(entries[:limit], 1):
        lines.append("RANK rank=%d id=%s time_ms=%d" % (index, ident, value))
    return lines
