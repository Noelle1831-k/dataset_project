"""Command router and stdin -> stdout execution loop for Shape Twist."""

import sys

from analytics import compute_stats, format_stats
from history import undo as undo_steps
from mutations import place_piece, register_piece
from parser import (
    parse_bounded,
    parse_int,
    parse_kind,
    parse_mask,
    parse_rect,
    split_tokens,
    valid_id,
)
from query import scan_rect
from ranking import rank_candidates
from store import create_engine, orient_cells, target_count


def handle_init(tokens):
    if len(tokens) != 4:
        print("ERR ARGS")
        return None
    width = parse_bounded(tokens[1], 1, 40)
    height = parse_bounded(tokens[2], 1, 40)
    if width is None or height is None:
        print("ERR INT")
        return None
    mask = parse_mask(tokens[3])
    if mask is None:
        print("ERR MASK")
        return None
    engine = create_engine(width, height, mask)
    print("OK INIT %d %d %d" % (width, height, target_count(engine)))
    return engine


def handle_piece(engine, tokens):
    if len(tokens) != 5:
        print("ERR ARGS")
        return
    piece_id = tokens[1]
    if not valid_id(piece_id):
        print("ERR ID")
        return
    kind = parse_kind(tokens[2])
    rot = parse_bounded(tokens[3], 0, 3)
    flip = parse_bounded(tokens[4], 0, 1)
    if kind is None or rot is None or flip is None:
        print("ERR PIECE")
        return
    cells = orient_cells(kind, rot, flip)
    error = register_piece(engine, piece_id, kind, rot, flip, cells)
    if error is not None:
        print("ERR " + error)
        return
    print("OK PIECE %s %d" % (piece_id, len(cells)))


def handle_place(engine, tokens):
    if len(tokens) != 4:
        print("ERR ARGS")
        return
    piece_id = tokens[1]
    if not valid_id(piece_id):
        print("ERR ID")
        return
    anchor_x = parse_int(tokens[2])
    anchor_y = parse_int(tokens[3])
    if anchor_x is None or anchor_y is None:
        print("ERR INT")
        return
    error, covered = place_piece(engine, piece_id, anchor_x, anchor_y)
    if error is not None:
        print("ERR " + error)
        return
    total = target_count(engine)
    covered_now = 0
    for y in range(engine.h):
        for x in range(engine.w):
            if engine.target[y][x] and engine.occupied[y][x] is not None:
                covered_now += 1
    print("OK PLACE %s %d %d %d %d" % (
        piece_id, anchor_x, anchor_y, covered_now, total))


def handle_undo(engine, tokens):
    if len(tokens) > 3:
        print("ERR ARGS")
        return
    steps = 1
    if len(tokens) == 3:
        steps = parse_int(tokens[2])
        if steps is None:
            print("ERR ARGS")
            return
    left = undo_steps(engine, steps)
    if left is None:
        print("ERR UNDO")
        return
    print("OK UNDO %d %d" % (steps, left))


def handle_query(engine, tokens):
    if len(tokens) != 5:
        print("ERR ARGS")
        return
    box = parse_rect(tokens, 1, engine.w, engine.h)
    if box is None:
        print("ERR RECT")
        return
    result = scan_rect(engine, box[0], box[1], box[2], box[3])
    print("QUERY %d %d %d %d %d" % (
        result["targets"], result["covered"], result["gaps"],
        result["free"], result["cov_bp"]))


def handle_rank(engine, tokens):
    if len(tokens) != 2:
        print("ERR ARGS")
        return
    limit = parse_bounded(tokens[1], 1, 1000)
    if limit is None:
        print("ERR RANGE")
        return
    rows, candidates = rank_candidates(engine, limit)
    print("RANK %d %d" % (len(rows), candidates))
    for row in rows:
        print("P %s %s %d %d %d" % (
            row["id"], row["kind"], row["fits"], row["x"], row["y"]))


def handle_stats(engine, tokens):
    if len(tokens) != 1:
        print("ERR ARGS")
        return
    print(format_stats(compute_stats(engine)))


def main():
    engine = None
    for line in sys.stdin:
        tokens = split_tokens(line)
        if not tokens:
            continue
        command = tokens[0].upper()
        if command == "QUIT":
            break
        if command == "INIT":
            engine = handle_init(tokens)
            continue
        if engine is None:
            print("ERR STATE")
            continue
        if command == "PIECE":
            handle_piece(engine, tokens)
        elif command == "PLACE":
            handle_place(engine, tokens)
        elif command == "UNDO":
            handle_undo(engine, tokens)
        elif command == "QUERY":
            handle_query(engine, tokens)
        elif command == "RANK":
            handle_rank(engine, tokens)
        elif command == "STATS":
            handle_stats(engine, tokens)
        else:
            print("ERR CMD")


if __name__ == "__main__":
    main()
