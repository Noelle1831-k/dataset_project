"""Read-only inspection: single file lookup and path substring scans."""

import parser as ps
import store as st_mod
from parser import expect


def handle_query(store, tokens):
    if not expect(tokens, 2):
        return "ERR SYNTAX"
    fid = tokens[1]
    if not ps.valid_id(fid):
        return "ERR ARG"
    item = store.code(fid)
    if item is None:
        return "ERR NOTFOUND"
    holder = item.lock if item.lock is not None else "-"
    return "FILE {} {} {} {} v{} lock={} patches={}".format(
        item.fid, item.path, item.owner, item.lines, item.version, holder, len(item.patches)
    )


def handle_find(store, tokens):
    if not expect(tokens, 2):
        return "ERR SYNTAX"
    needle = tokens[1]
    if not ps.valid_path(needle):
        return "ERR ARG"
    rows = []
    for item in store.files.values():
        if needle in item.path:
            rows.append((item.path, item.fid, item.lines, item.owner))
    rows.sort()
    lines = ["FIND {}".format(len(rows))]
    for path, fid, size, owner in rows:
        lines.append("F {} {} {} {}".format(fid, path, size, owner))
    return "\n".join(lines)
