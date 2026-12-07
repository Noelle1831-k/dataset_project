"""Command router and stdin/stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
from store import Store


MUTATING = ("ADD", "TRIM", "MERGE", "EFFECT", "AUDIO", "OVERLAY")


def fail(code):
    print(f"ERR {code}")


def parse_time(token):
    return parser.parse_bounded(token, 0, parser.MAX_TIME)


def parse_span(tokens):
    low = parse_time(tokens[1])
    high = parse_time(tokens[2])
    if low is None or high is None or low > high:
        return None
    return low, high


def handle_mutation(tokens):
    command = tokens[0]
    if command == "ADD" and len(tokens) == 6:
        cid = tokens[1]
        start = parse_time(tokens[2])
        duration = parser.parse_bounded(tokens[3], 1, parser.MAX_TIME)
        gain = parser.parse_bounded(tokens[5], -parser.MAX_GAIN, parser.MAX_GAIN)
        if not parser.valid_id(cid) or start is None or duration is None:
            return "ARG"
        if not parser.valid_kind(tokens[4]) or gain is None:
            return "ARG"
        result = mutations.add_clip(store, cid, start, duration, tokens[4], gain)
        return result
    if command == "TRIM" and len(tokens) == 3:
        cid = tokens[1]
        duration = parser.parse_bounded(tokens[2], 1, parser.MAX_TIME)
        if not parser.valid_id(cid) or duration is None:
            return "ARG"
        return mutations.trim_clip(store, cid, duration)
    if command == "MERGE" and len(tokens) == 4:
        if not all(parser.valid_id(tokens[index]) for index in (1, 2, 3)):
            return "ARG"
        return mutations.merge_clips(store, tokens[1], tokens[2], tokens[3])
    if command == "EFFECT" and len(tokens) == 4:
        cid = tokens[1]
        intensity = parser.parse_bounded(tokens[3], 0, parser.MAX_INTENSITY)
        if not parser.valid_id(cid) or not parser.valid_filter(tokens[2]) or intensity is None:
            return "ARG"
        return mutations.effect_clip(store, cid, tokens[2], intensity)
    if command == "AUDIO" and len(tokens) == 3:
        cid = tokens[1]
        gain = parser.parse_bounded(tokens[2], -parser.MAX_GAIN, parser.MAX_GAIN)
        if not parser.valid_id(cid) or gain is None:
            return "ARG"
        return mutations.audio_clip(store, cid, gain)
    if command == "OVERLAY" and len(tokens) == 3:
        cid = tokens[1]
        count = parser.parse_bounded(tokens[2], 0, parser.MAX_OVERLAYS)
        if not parser.valid_id(cid) or count is None:
            return "ARG"
        return mutations.overlay_clip(store, cid, count)
    return "SYNTAX"


def dispatch(tokens, store, undo_stack):
    command = tokens[0]
    if command == "UNDO":
        if len(tokens) != 1:
            fail("SYNTAX")
            return True
        action = undo_stack.undo(store)
        if action is None:
            fail("NOTHING")
        else:
            print(f"OK UNDO {action}")
        return True
    if command == "QUERY":
        span = parse_span(tokens) if len(tokens) == 3 else None
        if span is None:
            fail("SYNTAX" if len(tokens) != 3 else "ARG")
        else:
            query.render_query(store, span[0], span[1])
        return True
    if command == "RANK":
        limit = parser.parse_bounded(tokens[1], 1, 1000000) if len(tokens) == 2 else None
        if limit is None:
            fail("SYNTAX" if len(tokens) != 2 else "ARG")
        else:
            ranking.render_rank(store, limit)
        return True
    if command == "STATS":
        if len(tokens) != 1:
            fail("SYNTAX")
        else:
            analytics.render_stats(store)
        return True
    if command == "EXPORT":
        span = parse_span(tokens) if len(tokens) == 3 else None
        if span is None:
            fail("SYNTAX" if len(tokens) != 3 else "ARG")
        else:
            analytics.render_export(store, span[0], span[1])
        return True
    if command not in MUTATING:
        fail("SYNTAX")
        return True
    undo_stack.record(store, command)
    result = handle_mutation(tokens)
    if result is not None:
        undo_stack.discard_last()
        fail(result)
        return True
    if command == "ADD":
        print(f"OK ADD {tokens[1]}")
    elif command == "TRIM":
        print(f"OK TRIM {tokens[1]}")
    elif command == "MERGE":
        print(f"OK MERGE {tokens[3]}")
    elif command == "EFFECT":
        print(f"OK EFFECT {tokens[1]}")
    elif command == "AUDIO":
        print(f"OK AUDIO {tokens[1]}")
    else:
        print(f"OK OVERLAY {tokens[1]}")
    return True


def main():
    global store
    store = Store()
    undo_stack = history.History()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        tokens = parser.split_tokens(line)
        if tokens[0] == "QUIT":
            break
        dispatch(tokens, store, undo_stack)
    return 0


if __name__ == "__main__":
    sys.exit(main())
