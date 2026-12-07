"""Predicate filtering, stable multi-key sorting, and bounded selection."""
from domain import CityError, checked_int, checked_mode, checked_status

SORT_KEYS = ("minutes", "fare", "distance", "id")
ORDERS = ("asc", "desc")


class RouteQuery:
    """Validated route-selection criteria."""

    def __init__(self, fields):
        self.route_id = fields.get("id")
        self.mode = checked_mode(fields["mode"]) if "mode" in fields else None
        self.status = checked_status(fields["status"]) if "status" in fields else None
        self.origin = fields.get("from")
        self.target = fields.get("to")
        self.min_minutes = checked_int(fields.get("min_minutes", 1), 1, 1440)
        self.max_minutes = checked_int(fields.get("max_minutes", 1440), 1, 1440)
        self.min_fare = checked_int(fields.get("min_fare", 0), 0, 100000)
        self.max_fare = checked_int(fields.get("max_fare", 100000), 0, 100000)
        self.sort_key = fields.get("sort", "id")
        self.order = fields.get("order", "asc")
        self.limit = checked_int(fields.get("limit", 100), 1, 100)
        if self.sort_key not in SORT_KEYS or self.order not in ORDERS:
            raise CityError("ARG")
        if self.min_minutes > self.max_minutes or self.min_fare > self.max_fare:
            raise CityError("ARG")


def route_matches(route, query):
    """Apply all predicates in short-circuit order."""
    if query.route_id is not None and route["id"] != query.route_id:
        return False
    if query.mode is not None and route["mode"] != query.mode:
        return False
    if query.status is not None and route["status"] != query.status:
        return False
    if query.origin is not None and route["from"] != query.origin:
        return False
    if query.target is not None and route["to"] != query.target:
        return False
    if route["minutes"] < query.min_minutes or route["minutes"] > query.max_minutes:
        return False
    if route["fare"] < query.min_fare or route["fare"] > query.max_fare:
        return False
    return True


def sort_routes(routes, key, order):
    """Use stable passes so id remains the ascending tie-breaker."""
    ordered = sorted(routes, key=lambda route: route["id"])
    ordered.sort(key=lambda route: route[key], reverse=(order == "desc"))
    return ordered


def select_routes(routes, query):
    """Filter, sort, then truncate to the requested top-K."""
    selected = [route for route in routes if route_matches(route, query)]
    selected = sort_routes(selected, query.sort_key, query.order)
    return selected[:query.limit]
