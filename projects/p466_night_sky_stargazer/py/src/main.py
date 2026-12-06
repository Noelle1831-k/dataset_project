"""Command dispatcher and stdin -> stdout execution loop."""

import sys
from parser import tokenize, parse_int, valid_token, ID_MAX, CONS_MAX
from store import Store
import mutations
import history
import query
import ranking
import analytics

def emit(text):
    print(text)

def cmd_add(store, tokens):
    code = mutations.apply_add(store, tokens)
    if code is not None:
        emit("ERR " + code)
        return
    emit("OK ADD " + tokens[1])

def cmd_update(store, tokens):
    code = mutations.apply_update(store, tokens)
    if code is not None:
        emit("ERR " + code)
        return
    emit("OK UPDATE " + tokens[1])

def cmd_delete(store, tokens):
    code = mutations.apply_delete(store, tokens)
    if code is not None:
        emit("ERR " + code)
        return
    emit("OK DEL " + tokens[1])

def cmd_list(store, tokens):
    if len(tokens) != 4:
        emit("ERR E_ARGS")
        return
    cons = tokens[1]
    if cons != "*" and not valid_token(cons, CONS_MAX):
        emit("ERR E_ARGS")
        return
    low = parse_int(tokens[2])
    high = parse_int(tokens[3])
    if low is None or high is None:
        emit("ERR E_ARGS")
        return
    rows = query.list_range(store, cons, low, high)
    emit("COUNT " + str(len(rows)))
    for star in rows:
        emit("STAR " + star.sid + " " + star.name + " " + str(star.mag)
             + " " + str(star.ra) + " " + str(star.dec) + " " + star.cons)

def cmd_rank(store, tokens):
    if len(tokens) != 3:
        emit("ERR E_ARGS")
        return
    k = parse_int(tokens[1])
    if k is None:
        emit("ERR E_ARGS")
        return
    if k < 0 or k > 10000:
        emit("ERR E_DOMAIN")
        return
    key = tokens[2]
    if key not in ranking.RANK_KEYS:
        emit("ERR E_PARAM")
        return
    rows = ranking.top_k(store, k, key)
    emit("RANK " + str(len(rows)))
    position = 1
    while position <= len(rows):
        star = rows[position - 1]
        emit("RANK " + str(position) + " " + star.sid + " "
             + str(ranking.key_value(star, key)))
        position += 1

def cmd_zoom(store, tokens):
    if len(tokens) != 5:
        emit("ERR E_ARGS")
        return
    box = []
    for i in range(1, 5):
        value = parse_int(tokens[i])
        if value is None:
            emit("ERR E_ARGS")
            return
        box.append(value)
    if box[0] < 0 or box[1] > 360000 or box[2] < -90000 or box[3] > 90000:
        emit("ERR E_DOMAIN")
        return
    count, best = query.zoom_box(store, box[0], box[1], box[2], box[3])
    label = "-" if best is None else best.sid
    emit("ZOOM " + str(count) + " " + label)

def cmd_stats(store, tokens):
    if len(tokens) != 2:
        emit("ERR E_ARGS")
        return
    cons = tokens[1]
    if cons != "*" and not valid_token(cons, CONS_MAX):
        emit("ERR E_ARGS")
        return
    parts = analytics.summarize(store, cons)
    emit("STATS " + " ".join(str(part) for part in parts))

def cmd_undo(store, tokens):
    if len(tokens) != 2:
        emit("ERR E_ARGS")
        return
    count = parse_int(tokens[1])
    if count is None:
        emit("ERR E_ARGS")
        return
    if count < 0 or count > 100000:
        emit("ERR E_DOMAIN")
        return
    applied = history.undo(store, count)
    emit("UNDO " + str(applied) + " " + str(history.pending(store)))

def dispatch(store, line):
    tokens = tokenize(line)
    if len(tokens) == 0:
        return True
    head = tokens[0]
    if head == "QUIT":
        return False
    if head == "ADD":
        cmd_add(store, tokens)
    elif head == "UPDATE":
        cmd_update(store, tokens)
    elif head == "DEL":
        cmd_delete(store, tokens)
    elif head == "LIST":
        cmd_list(store, tokens)
    elif head == "RANK":
        cmd_rank(store, tokens)
    elif head == "ZOOM":
        cmd_zoom(store, tokens)
    elif head == "STATS":
        cmd_stats(store, tokens)
    elif head == "UNDO":
        cmd_undo(store, tokens)
    else:
        emit("ERR E_CMD")
    return True

def main():
    store = Store()
    running = True
    data = sys.stdin.read()
    lines = data.split("\n")
    index = 0
    while running and index < len(lines):
        line = lines[index].strip()
        index += 1
        if line == "":
            continue
        running = dispatch(store, line)
    return 0

if __name__ == "__main__":
    sys.exit(main())
