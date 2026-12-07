"""Predicate filtering and deterministic multi-key ranking."""
from lexer import CliError, decode_fields, parse_int, parse_mode
from domain import MODES, score_route

SORT_KEYS = ("score", "time", "fare", "id")

def _mode(fields):
    token = parse_mode(fields["mode"])
    if token != "ALL" and token not in MODES:
        raise CliError("ERR_ARG")
    return token

def sort_key(route, ordering):
    """Build the canonical sort key for a route."""
    if ordering == "score":
        return (-score_route(route), route.minutes, route.fare, route.id)
    if ordering == "time":
        return (route.minutes, route.fare, route.id)
    if ordering == "fare":
        return (route.fare, route.minutes, route.id)
    return (route.id,)

def filter_routes(registry, tokens):
    """Filter routes by mode and inclusive maxima, then sort them."""
    fields = decode_fields(tokens,
                           ("mode", "max_minutes", "max_fare", "max_transfers", "sort"),
                           ("mode", "max_minutes", "max_fare", "max_transfers"))
    mode = _mode(fields)
    minutes = parse_int(fields["max_minutes"], 1, 1440)
    fare = parse_int(fields["max_fare"], 0, 100000)
    transfers = parse_int(fields["max_transfers"], 0, 10)
    ordering = fields.get("sort", "score")
    if ordering not in SORT_KEYS:
        raise CliError("ERR_ARG")
    hits = [route for route in registry.all_routes()
            if (mode == "ALL" or route.mode == mode)
            and route.minutes <= minutes and route.fare <= fare
            and route.transfers <= transfers]
    hits.sort(key=lambda route: sort_key(route, ordering))
    ids = ",".join(route.id for route in hits) if hits else "-"
    return "FILTER count={} ids={}".format(len(hits), ids)

def rank_routes(registry, tokens):
    """Return the top-K routes by efficiency score."""
    fields = decode_fields(tokens, ("mode", "k"), ("mode", "k"))
    mode = _mode(fields)
    limit = parse_int(fields["k"], 1, 50)
    hits = [route for route in registry.all_routes()
            if mode == "ALL" or route.mode == mode]
    if not hits:
        raise CliError("ERR_EMPTY")
    hits.sort(key=lambda route: sort_key(route, "score"))
    chosen = hits[:limit]
    cells = ["{}:{}".format(route.id, score_route(route)) for route in chosen]
    return "RANK count={} ids={}".format(len(chosen), ",".join(cells))
