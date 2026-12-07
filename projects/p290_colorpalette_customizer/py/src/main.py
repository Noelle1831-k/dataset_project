import sys
import parser
import history
import ranking
import analytics
import mutations
from store import Store, find_palette


def dispatch(store, tokens):
    command = parser.clean_line(tokens[0]).upper() if tokens else ""
    if command == "QUIT":
        return (None if len(tokens) == 1 else "ERR ARGS")
    if command == "PAL":
        if len(tokens) != 3:
            return "ERR ARGS"
        return mutations.palette_create(store, tokens[1], tokens[2])
    if command == "ADD":
        if len(tokens) != 3:
            return "ERR ARGS"
        return mutations.swatch_add(store, tokens[1], tokens[2])
    if command == "ADJUST":
        if len(tokens) != 6:
            return "ERR ARGS"
        return mutations.swatch_adjust(store, tokens[1], tokens[2], tokens[3], tokens[4], tokens[5])
    if command == "MIX":
        if len(tokens) != 5:
            return "ERR ARGS"
        return mutations.swatch_mix(store, tokens[1], tokens[2], tokens[3], tokens[4])
    if command == "UNDO":
        if len(tokens) != 1:
            return "ERR ARGS"
        if not history.restore(store):
            return "ERR EMPTY"
        total = sum(len(palette.colors) for palette in store.palettes.values())
        return "OK UNDO " + str(total)
    if command == "RANK":
        if len(tokens) != 3 and len(tokens) != 5:
            return "ERR ARGS"
        palette = find_palette(store, tokens[1])
        if palette is None:
            return "ERR NOTFOUND"
        count = parser.parse_int(tokens[2])
        if count is None:
            return "ERR SYNTAX"
        if not parser.in_range(count, 0, 64):
            return "ERR RANGE"
        low = 0
        high = 255
        if len(tokens) == 5:
            low = parser.parse_int(tokens[3])
            high = parser.parse_int(tokens[4])
            if low is None or high is None:
                return "ERR SYNTAX"
            if not parser.in_range(low, 0, 255) or not parser.in_range(high, 0, 255):
                return "ERR RANGE"
            if low > high:
                return "ERR RANGE"
        return ranking.rank_text(palette, count, low, high)
    if command == "STATS":
        if len(tokens) != 2:
            return "ERR ARGS"
        palette = find_palette(store, tokens[1])
        if palette is None:
            return "ERR NOTFOUND"
        return analytics.stats_text(palette)
    return "ERR UNKNOWN"


def main():
    store = Store()
    for raw in sys.stdin:
        line = parser.clean_line(raw)
        if not line:
            continue
        tokens = parser.split_tokens(line)
        result = dispatch(store, tokens)
        if result is None:
            break
        print(result)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
