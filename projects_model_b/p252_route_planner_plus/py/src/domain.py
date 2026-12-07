"""Route entity, mode constants and deterministic integer scoring."""

from dataclasses import dataclass

from lexer import CliError

MODE_SPEED = {"WALK": 80, "BUS": 500, "CAR": 750}
MODE_ORDER = ("WALK", "BUS", "CAR")
DISTANCE_MIN = 1
DISTANCE_MAX = 10000000
COST_MAX = 1000000000


def parse_mode(raw):
    """Decode a transportation mode case-insensitively."""
    value = raw.upper()
    if value not in MODE_SPEED:
        raise CliError("BAD_ARGS")
    return value


@dataclass(frozen=True)
class Route:
    """Immutable route state used by journals and snapshots."""

    rid: str
    mode: str
    distance: int
    traffic: int
    cost: int


def build_route(rid, mode, distance, traffic, cost):
    """Construct a validated route entity."""
    if distance < DISTANCE_MIN or distance > DISTANCE_MAX:
        raise CliError("BAD_ARGS")
    if traffic < 0 or traffic > 100:
        raise CliError("BAD_ARGS")
    if cost < 0 or cost > COST_MAX:
        raise CliError("BAD_ARGS")
    return Route(rid, parse_mode(mode), distance, traffic, cost)


def travel_minutes(route):
    """Return congestion-adjusted travel minutes using floor division."""
    congestion = 10000 + route.traffic * 50
    return (route.distance * congestion) // (MODE_SPEED[route.mode] * 10000)


def route_score(route):
    """Return a cost-aware composite rank score; smaller is better."""
    return travel_minutes(route) * 1000 + route.cost // 50


def render_route(route, rank=None, head="ROUTE"):
    """Render one canonical route record."""
    prefix = head
    parts = [prefix]
    if rank is not None:
        parts.append("rank=%d" % rank)
    parts.extend(("id=" + route.rid, "mode=" + route.mode,
                  "distance=%d" % route.distance, "traffic=%d" % route.traffic,
                  "cost=%d" % route.cost, "minutes=%d" % travel_minutes(route),
                  "score=%d" % route_score(route)))
    return " ".join(parts)
