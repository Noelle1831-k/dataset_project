import sys

try:
    from . import mutations, parser, query, ranking, analytics
    from .store import new_store
    from . import history
except ImportError:
    from os import path

    sys.path.insert(0, path.dirname(path.abspath(__file__)))
    import analytics
    import history
    import mutations
    import parser
    import query
    import ranking
    from store import new_store

HANDLERS = {
    "MEMBER": mutations.cmd_member,
    "TASK": mutations.cmd_task,
    "ASSIGN": mutations.cmd_assign,
    "LOG": mutations.cmd_log,
    "STATUS": mutations.cmd_status,
    "DEL": mutations.cmd_del,
    "LIST": query.cmd_list,
    "RANK": ranking.cmd_rank,
    "STATS": analytics.cmd_stats,
}


def handle(store, cmd, args):
    if cmd == "UNDO":
        return history.undo(store)
    if cmd == "NOW":
        if len(args) != 1:
            return "ERR ARG"
        day = parser.parse_int(args[0])
        if day is None:
            return "ERR ARG"
        if not parser.in_range(day, 0, 100000):
            return "ERR RANGE"
        store["now"] = day
        return "OK NOW " + str(day)
    handler = HANDLERS.get(cmd)
    if handler is None:
        return "ERR CMD"
    return handler(store, args)


def run():
    store = new_store()
    for line in sys.stdin:
        cmd, args = parser.split_command(line)
        if cmd is None:
            continue
        if cmd == "QUIT":
            break
        print(handle(store, cmd, args))
    return 0


if __name__ == "__main__":
    sys.exit(run())
