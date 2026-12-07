"""Filtered listing with deterministic risk/ID ordering."""

from parser import valid_kind

STATUS_WORDS = ("OPEN", "QUARANTINED", "REMOVED", "ALL")


def do_list(store, args):
    if len(args) < 1 or len(args) > 2:
        return ["ERR ARGS"]
    status = args[0].upper()
    if status not in STATUS_WORDS:
        return ["ERR BAD_STATUS"]
    kind = None
    if len(args) == 2:
        if not valid_kind(args[1]):
            return ["ERR BAD_KIND"]
        kind = args[1]
    rows = store.select("ALL" if status == "ALL" else status.lower())
    if kind is not None:
        rows = [item for item in rows if item.kind == kind]
    rows.sort(key=lambda item: (-item.risk, item.id))
    lines = ["OK LIST %d" % len(rows)]
    for item in rows:
        lines.append("%s %s %d %d %s %s" % (
            item.id, item.kind, item.risk, item.obs, item.status, item.name))
    return lines
