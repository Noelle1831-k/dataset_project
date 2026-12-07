from parser import parse_int, arity
import analytics


def cmd_rank(state, tokens):
    if not arity(tokens, 2):
        print("ERR SYNTAX")
        return
    k = parse_int(tokens[1], 1, 64)
    if k is None:
        print("ERR ARG")
        return
    rows = []
    for f in state.facilities:
        rows.append((-analytics.score(f), -f.income, f.fid, f))
    rows.sort()
    count = min(k, len(rows))
    print(f"RANK {count}")
    pos = 1
    for _, _, _, f in rows[:count]:
        print(f"R {pos} {f.fid} {f.kind} {analytics.score(f)} {f.income}")
        pos += 1
