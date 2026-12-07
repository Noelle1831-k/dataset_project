try:
    from . import parser
    from .store import progress_of
except ImportError:
    import parser
    from store import progress_of


def rank_key(task):
    return (-task["priority"], task["deadline"], task["id"])


def ordered_tasks(store):
    tasks = list(store["tasks"].values())
    tasks.sort(key=rank_key)
    return tasks


def format_rank_line(task):
    return "RANK %s %d %d %d" % (
        task["id"],
        task["priority"],
        task["deadline"],
        progress_of(task),
    )


def cmd_rank(store, args):
    if len(args) != 1:
        return "ERR ARG"
    limit = parser.parse_int(args[0])
    if limit is None:
        return "ERR ARG"
    if not parser.in_range(limit, 0, 100000):
        return "ERR RANGE"
    tasks = ordered_tasks(store)
    lines = []
    index = 0
    while index < len(tasks) and index < limit:
        lines.append(format_rank_line(tasks[index]))
        index += 1
    lines.append("END " + str(index))
    return "\n".join(lines)
