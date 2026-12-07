try:
    from . import parser
    from .store import find_member, progress_of, sorted_task_ids
except ImportError:
    import parser
    from store import find_member, progress_of, sorted_task_ids


def select_rows(store, member, status):
    rows = []
    for tid in sorted_task_ids(store):
        task = store["tasks"][tid]
        if member is not None and task["assignee"] != member:
            continue
        if status is not None and task["status"] != status:
            continue
        rows.append(task)
    return rows


def format_list_line(task):
    return "LIST %s %s %s %d %d %d" % (
        task["id"],
        task["assignee"],
        task["status"],
        task["priority"],
        task["deadline"],
        progress_of(task),
    )


def cmd_list(store, args):
    if len(args) > 2:
        return "ERR ARG"
    member = None
    status = None
    if len(args) >= 1:
        if args[0].upper() != "ALL":
            member = args[0]
            if find_member(store, member) is None:
                return "ERR NOTFOUND"
    if len(args) == 2:
        status = parser.parse_status(args[1])
        if status is None:
            return "ERR ARG"
    rows = select_rows(store, member, status)
    lines = []
    for task in rows:
        lines.append(format_list_line(task))
    lines.append("END " + str(len(rows)))
    return "\n".join(lines)
