"""Protocol router and stdin/stdout event loop."""
import sys
from domain import GENRES, genre_valid
from journal import JournalLog
from lexer import parse_int, parse_request, valid_id
from metrics import mean_int, lower_median, render_summary, render_track, summarize
from ops import OperationEngine
from registry import Registry
from search import SORT_FIELDS, filter_tracks, leaderboard

REGISTER_KEYS = {"id", "genre", "confidence", "energy", "tempo"}
UPDATE_KEYS = {"id", "confidence", "energy", "tempo"}
FILTER_KEYS = {"genre", "min_confidence", "max_confidence", "min_energy", "max_energy",
               "max_tempo", "sort", "order", "limit"}


def _int_pairs(pairs, keys):
    """Decode selected numeric fields, returning (values, error)."""
    values = {}
    for key in keys:
        if key not in pairs:
            continue
        number = parse_int(pairs[key])
        if number is None:
            return None, "ERR SYNTAX"
        values[key] = number
    return values, None


def handle(engine, registry, command, pairs):
    """Dispatch one parsed request and return output lines plus stop flag."""
    if command in ("EXIT", "QUIT"):
        if pairs:
            return ["ERR ARG"], False
        return [], True
    if command == "REGISTER":
        if set(pairs) != REGISTER_KEYS:
            return ["ERR ARG"], False
        if not valid_id(pairs["id"]) or not genre_valid(pairs["genre"]):
            return ["ERR ARG"], False
        numbers, error = _int_pairs(pairs, ("confidence", "energy", "tempo"))
        if error:
            return [error], False
        ok, line = engine.register(pairs["id"], pairs["genre"], numbers["confidence"],
                                   numbers["energy"], numbers["tempo"])
        return [line], False
    if command == "UPDATE":
        if "id" not in pairs or set(pairs) - UPDATE_KEYS or len(pairs) < 2:
            return ["ERR ARG"], False
        if not valid_id(pairs["id"]):
            return ["ERR ARG"], False
        changes, error = _int_pairs(pairs, ("confidence", "energy", "tempo"))
        if error:
            return [error], False
        ok, line = engine.update(pairs["id"], changes)
        return [line], False
    if command == "REMOVE":
        if set(pairs) != {"id"} or not valid_id(pairs["id"]):
            return ["ERR ARG"], False
        ok, line = engine.remove(pairs["id"])
        return [line], False
    if command == "ROLLBACK":
        if pairs:
            return ["ERR ARG"], False
        ok, line = engine.rollback()
        return [line], False
    if command == "FILTER":
        return _handle_filter(registry, pairs)
    if command == "LEADERBOARD":
        return _handle_leaderboard(registry, pairs)
    if command == "INSPECT":
        return _handle_inspect(registry, pairs)
    return ["ERR SYNTAX"], False


def _handle_filter(registry, pairs):
    """Validate and render FILTER."""
    if set(pairs) - FILTER_KEYS:
        return ["ERR ARG"], False
    spec = {}
    if "genre" in pairs:
        if pairs["genre"] not in GENRES:
            return ["ERR ARG"], False
        spec["genre"] = pairs["genre"]
    numbers, error = _int_pairs(pairs, ("min_confidence", "max_confidence", "min_energy",
                                        "max_energy", "max_tempo", "limit"))
    if error:
        return [error], False
    for key, value in numbers.items():
        if key == "limit" and not 1 <= value <= 100:
            return ["ERR RANGE"], False
        if key == "min_confidence" and not 0 <= value <= 10000:
            return ["ERR RANGE"], False
        if key == "max_confidence" and not 0 <= value <= 10000:
            return ["ERR RANGE"], False
        if key in ("min_energy", "max_energy") and not 0 <= value <= 100:
            return ["ERR RANGE"], False
        if key == "max_tempo" and not 40 <= value <= 300:
            return ["ERR RANGE"], False
    spec.update({key: value for key, value in numbers.items() if key != "limit"})
    if spec.get("min_confidence", 0) > spec.get("max_confidence", 10000):
        return ["ERR ARG"], False
    if spec.get("min_energy", 0) > spec.get("max_energy", 100):
        return ["ERR ARG"], False
    field = pairs.get("sort", "id")
    direction = pairs.get("order", "asc")
    if field not in SORT_FIELDS or direction not in ("asc", "desc"):
        return ["ERR ARG"], False
    matched = filter_tracks(registry.tracks(), spec, field, direction, numbers.get("limit"))
    summary = summarize(filter_tracks(registry.tracks(), spec, field, direction))
    lines = [f"FILTER count={summary['count']} mean_confidence={summary['mean_confidence']} "
             f"median_confidence={summary['median_confidence']}"]
    lines.extend(f"ROW {track.ident} {track.genre} {track.confidence} {track.energy} {track.tempo}"
                 for track in matched)
    return lines, False


def _handle_leaderboard(registry, pairs):
    """Validate and render LEADERBOARD."""
    if set(pairs) - {"metric", "genre", "limit"}:
        return ["ERR ARG"], False
    metric = pairs.get("metric", "confidence")
    if metric not in ("confidence", "energy", "tempo"):
        return ["ERR ARG"], False
    genre = pairs.get("genre")
    if genre is not None and genre not in GENRES:
        return ["ERR ARG"], False
    limit = 5
    if "limit" in pairs:
        limit = parse_int(pairs["limit"])
        if limit is None:
            return ["ERR SYNTAX"], False
        if not 1 <= limit <= 100:
            return ["ERR RANGE"], False
    eligible, top = leaderboard(registry.tracks(), metric, genre, limit)
    values = [getattr(track, metric) for track in eligible]
    mean_value = mean_int(values)
    median_value = lower_median(values)
    lines = [f"LEADERBOARD count={len(eligible)} mean={mean_value} median={median_value}"]
    for rank, track in enumerate(top, 1):
        lines.append(f"RANK {rank} {track.ident} {getattr(track, metric)}")
    return lines, False


def _handle_inspect(registry, pairs):
    """Handle detailed and aggregate inspection forms."""
    if set(pairs) == {"summary"} and pairs["summary"] == "1":
        return [render_summary(summarize(registry.tracks()))], False
    if set(pairs) == {"id"} and valid_id(pairs["id"]):
        track = registry.get(pairs["id"])
        if track is None:
            return ["ERR NOT_FOUND"], False
        return [render_track(track)], False
    return ["ERR ARG"], False


def main():
    """Read protocol lines until EOF or an exit command."""
    registry = Registry()
    engine = OperationEngine(registry, JournalLog())
    for line in sys.stdin:
        request = parse_request(line)
        if request is None:
            print("ERR SYNTAX")
            continue
        command, pairs = request
        if not command:
            continue
        lines, stop = handle(engine, registry, command, pairs)
        for output in lines:
            print(output)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
