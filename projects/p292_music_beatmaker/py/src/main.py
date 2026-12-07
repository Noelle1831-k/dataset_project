import sys

from analytics import compute_stats, format_stats
from history import undo_last
from mutations import add_hit, change_config, delete_hit, set_hit
from parser import bounded, checked_line, is_field, is_id, is_sound
from query import query_hits
from ranking import top_ranked
from store import find_hit, make_state


def error(code):
    return [f"ERR {code}"]


def handle_config(state, tokens):
    if len(tokens) != 4:
        return error("ARGS")
    values = []
    for token in tokens[1:]:
        value, code = bounded(token, 0, 300)
        if code:
            return error(code)
        values.append(value)
    bpm, swing, grid = values
    if bpm < 40 or bpm > 300 or swing > 100 or grid < 1 or grid > 16:
        return error("RANGE")
    change_config(state, bpm, swing, grid)
    return [f"OK CONFIG bpm={bpm} swing={swing} grid={grid}"]


def handle_add(state, tokens):
    if len(tokens) != 5:
        return error("ARGS")
    hit_id, sound = tokens[1], tokens[2]
    if not is_id(hit_id):
        return error("ID")
    if not is_sound(sound):
        return error("SOUND")
    step, code = bounded(tokens[3], 0, 63)
    if code:
        return error(code)
    velocity, code = bounded(tokens[4], 1, 127)
    if code:
        return error(code)
    code = add_hit(state, hit_id, sound, step, velocity)
    if code:
        return error(code)
    return [f"OK ADD {hit_id}"]


def handle_set(state, tokens):
    if len(tokens) != 4:
        return error("ARGS")
    hit_id, field, raw = tokens[1], tokens[2], tokens[3]
    if not is_id(hit_id):
        return error("ID")
    if not is_field(field):
        return error("FIELD")
    if find_hit(state, hit_id) is None:
        return error("NOTFOUND")
    if field == "sound":
        if not is_sound(raw):
            return error("SOUND")
        value = raw
    else:
        value, code = bounded(raw, 0, 63 if field == "step" else 127)
        if code:
            return error(code)
        if field == "vel" and value < 1:
            return error("RANGE")
    code = set_hit(state, hit_id, field, value)
    if code:
        return error(code)
    return [f"OK SET {hit_id} {field} {value}"]


def handle_del(state, tokens):
    if len(tokens) != 2:
        return error("ARGS")
    hit_id = tokens[1]
    if not is_id(hit_id):
        return error("ID")
    code = delete_hit(state, hit_id)
    if code:
        return error(code)
    return [f"OK DEL {hit_id}"]


def handle_undo(state, tokens):
    if len(tokens) != 1:
        return error("ARGS")
    record = undo_last(state)
    if record is None:
        return error("EMPTY")
    return [f"OK UNDO {record['kind']} {record['id']}"]


def handle_query(state, tokens):
    if len(tokens) != 4:
        return error("ARGS")
    sound = tokens[1]
    if sound != "*" and not is_sound(sound):
        return error("SOUND")
    low, code = bounded(tokens[2], 0, 63)
    if code:
        return error(code)
    high, code = bounded(tokens[3], 0, 63)
    if code:
        return error(code)
    if low > high:
        return error("RANGE")
    hits = query_hits(state, sound, low, high)
    lines = [f"Q {len(hits)}"]
    for hit in hits:
        lines.append(f"H {hit['id']} {hit['sound']} {hit['step']} {hit['vel']}")
    return lines


def handle_rank(state, tokens):
    if len(tokens) != 2:
        return error("ARGS")
    limit, code = bounded(tokens[1], 1, 100)
    if code:
        return error(code)
    ranked = top_ranked(state, limit)
    lines = [f"K {len(ranked)}"]
    for entry in ranked:
        lines.append(f"R {entry['rank']} {entry['id']} {entry['score']}")
    return lines


def handle_stats(state, tokens):
    if len(tokens) != 1:
        return error("ARGS")
    return [format_stats(compute_stats(state))]


def dispatch(state, tokens):
    command = tokens[0]
    if command == "CONFIG":
        return handle_config(state, tokens)
    if command == "ADD":
        return handle_add(state, tokens)
    if command == "SET":
        return handle_set(state, tokens)
    if command == "DEL":
        return handle_del(state, tokens)
    if command == "UNDO":
        return handle_undo(state, tokens)
    if command == "QUERY":
        return handle_query(state, tokens)
    if command == "RANK":
        return handle_rank(state, tokens)
    if command == "STATS":
        return handle_stats(state, tokens)
    return error("CMD")


def main():
    state = make_state()
    for raw_line in sys.stdin:
        tokens = checked_line(raw_line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        for line in dispatch(state, tokens):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
