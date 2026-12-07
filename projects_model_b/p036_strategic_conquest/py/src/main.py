"""stdin-to-stdout command router for the Strategic Conquest engine."""
import sys
from domain import TERRAINS, province_status
from journal import JournalLog
from lexer import missing_keys, parse_identifier, parse_integer, parse_request, unknown_keys
from metrics import render_province, render_rank, report_header, summarize_scores
from ops import OperationEngine
from registry import Registry
from search import apply_top, collect_rankings, filter_provinces
from domain import NEUTRAL, STATUS_HELD, STATUS_NEUTRAL


def emit(text: str) -> None:
    """Write one canonical output line."""
    print(text)


def handle_init(request, engine):
    """Validate INIT fields and apply the one-time world creation."""
    if unknown_keys(request.pairs, {"provinces"}) or missing_keys(request.pairs, {"provinces"}):
        emit("ERR ARG")
        return "ERR ARG", False
    error, payload = engine.initialize(request.pairs.get("provinces"))
    if error is not None:
        emit(error)
    else:
        emit(f"OK INIT provinces={payload['provinces']} turn={payload['turn']}")
    return error, False


def handle_register(request, engine):
    """Validate REGISTER fields and recruit an army."""
    if unknown_keys(request.pairs, {"army", "owner", "strength"}) or missing_keys(request.pairs, {"army", "owner", "strength"}):
        emit("ERR ARG")
        return "ERR ARG", False
    error, payload = engine.register(
        request.pairs.get("army"), request.pairs.get("owner"), request.pairs.get("strength")
    )
    if error is not None:
        emit(error)
    else:
        army = payload["army"]
        emit(
            f"OK REGISTER army={army.aid} owner={army.owner} "
            f"strength={army.strength} turn={payload['turn']}"
        )
    return error, False


def handle_act(request, engine):
    """Validate ACT fields and emit one combat result."""
    if unknown_keys(request.pairs, {"army", "target"}) or missing_keys(request.pairs, {"army", "target"}):
        emit("ERR ARG")
        return "ERR ARG", False
    error, payload = engine.act(request.pairs.get("army"), request.pairs.get("target"))
    if error is not None:
        emit(error)
    else:
        army, province = payload["army"], payload["province"]
        emit(
            f"OK ACT army={army.aid} target={province.pid} result={payload['result']} "
            f"owner={province.owner} garrison={province.garrison} "
            f"strength={payload['strength']} turn={payload['turn']}"
        )
    return error, False


def handle_rollback(request, registry, journal):
    """Rewind a bounded number of snapshots and report journal depth."""
    if unknown_keys(request.pairs, {"steps"}) or missing_keys(request.pairs, {"steps"}):
        emit("ERR ARG")
        return False
    steps, error = parse_integer(request.pairs.get("steps"), 1, 12)
    if error is not None:
        emit(error)
        return False
    error, depth = journal.rollback(registry, steps)
    if error is not None:
        emit(error)
    else:
        emit(f"OK ROLLBACK steps={steps} entries={depth} turn={registry.turn}")
    return False


def decode_filters(pairs):
    """Decode and bound-check all FILTER fields, returning (filters, error)."""
    allowed = {"owner", "terrain", "status", "min_garrison"}
    if unknown_keys(pairs, allowed):
        return None, "ERR ARG"
    filters = {}
    if "owner" in pairs:
        owner, error = parse_identifier(pairs["owner"])
        if error is not None:
            return None, error
        filters["owner"] = owner
    if "terrain" in pairs:
        if pairs["terrain"] not in TERRAINS:
            return None, "ERR ARG"
        filters["terrain"] = pairs["terrain"]
    if "status" in pairs:
        if pairs["status"] not in (STATUS_NEUTRAL, STATUS_HELD):
            return None, "ERR ARG"
        filters["status"] = pairs["status"]
    if "min_garrison" in pairs:
        minimum, error = parse_integer(pairs["min_garrison"], 0, 999)
        if error is not None:
            return None, error
        filters["min_garrison"] = minimum
    return filters, None


def handle_filter(request, registry):
    """Print count and canonical records for a province predicate scan."""
    if not registry.initialized:
        emit("ERR STATE")
        return False
    filters, error = decode_filters(request.pairs)
    if error is not None:
        emit(error)
        return False
    selected = filter_provinces(registry, filters)
    emit(f"OK FILTER count={len(selected)}")
    for province in selected:
        emit(render_province(province))
    return False


def handle_report(request, registry):
    """Print integer score statistics and an optionally truncated leaderboard."""
    if not registry.initialized:
        emit("ERR STATE")
        return False
    if unknown_keys(request.pairs, {"top"}):
        emit("ERR ARG")
        return False
    top, error = parse_integer(request.pairs.get("top", "0"), 0, 12)
    if error is not None:
        emit(error)
        return False
    rankings = collect_rankings(registry)
    summary = summarize_scores([row["score"] for row in rankings])
    emit(report_header(registry.totals(), len(rankings), summary))
    for position, row in enumerate(apply_top(rankings, top), start=1):
        emit(render_rank(position, row))
    return False


def dispatch(request, registry, journal, engine):
    """Map a decoded verb to a handler and report whether the stream ends."""
    if request.error is not None:
        emit(request.error)
        return False
    if request.verb == "":
        return False
    if request.verb == "EXIT" or request.verb == "QUIT":
        if request.pairs:
            emit("ERR ARG")
            return False
        return True
    if request.verb == "INIT":
        return handle_init(request, engine)[1]
    if request.verb == "REGISTER":
        return handle_register(request, engine)[1]
    if request.verb == "ACT":
        return handle_act(request, engine)[1]
    if request.verb == "ROLLBACK":
        return handle_rollback(request, registry, journal)
    if request.verb == "FILTER":
        return handle_filter(request, registry)
    if request.verb == "REPORT":
        return handle_report(request, registry)
    emit("ERR CMD")
    return False


def main() -> int:
    """Consume stdin until EOF or an explicit exit request."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for line in sys.stdin:
        request = parse_request(line)
        if dispatch(request, registry, journal, engine):
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
