"""FamilyHealthTracker stdin-to-stdout command dispatcher."""

import sys
import parser
import store as data
import mutations
import history
import analytics
import ranking


def run_report(st, parts):
    if len(parts) < 2:
        return ["ERR E_ARGS"]
    mode = parts[1]
    if mode == "TOP":
        if len(parts) != 4:
            return ["ERR E_ARGS"]
        kind = parts[2]
        if not mutations.kind_valid(kind):
            return ["ERR E_KIND"]
        limit = parser.parse_int(parts[3])
        if limit is None:
            return ["ERR E_ARGS"]
        if limit < 1 or limit > 50:
            return ["ERR E_TOP"]
        return ranking.top_report(st, kind, limit)
    if mode == "ALL":
        if len(parts) != 2:
            return ["ERR E_ARGS"]
        return analytics.report_all(st)
    if len(parts) != 2:
        return ["ERR E_ARGS"]
    mid = parts[1]
    if not parser.is_member_id(mid):
        return ["ERR E_ID"]
    return analytics.report_member(st, mid)


def dispatch(st, parts):
    command = parts[0]
    if command == "MEMBER":
        if len(parts) < 2:
            return "ERR E_ARGS"
        sub = parts[1]
        if sub == "ADD":
            return mutations.member_add(st, parts)
        if sub == "SET":
            return mutations.member_set(st, parts)
        if sub == "DEL":
            return mutations.member_del(st, parts)
        return "ERR E_CMD"
    if command == "VITAL":
        return mutations.vital_add(st, parts)
    if command == "GOAL":
        return mutations.goal_set(st, parts)
    if command == "EVENT":
        return mutations.event_add(st, parts)
    if command == "COMPLETE":
        return mutations.event_complete(st, parts)
    if command == "UNDO":
        if len(parts) != 1:
            return "ERR E_ARGS"
        return history.undo_last(st)
    if command == "REPORT":
        return run_report(st, parts)
    return "ERR E_CMD"


def execute_line(st, line):
    if line.strip() == "QUIT":
        return False, []
    parts = parser.tokenize(line)
    if not parts:
        return True, []
    result = dispatch(st, parts)
    if isinstance(result, list):
        return True, result
    return True, [result]


def main():
    st = data.new_store()
    for raw in sys.stdin:
        active, lines = execute_line(st, raw.rstrip("\n"))
        if not active:
            break
        for line in lines:
            print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
