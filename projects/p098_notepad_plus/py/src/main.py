import sys

from parser import fixed_fields, line_blank, parse_uint, split_head, strip_eol
from store import Workspace, find_doc
from history import History, history_depth, undo
from mutations import command_erase, command_open, command_replace, command_write
from query import search_doc
from analytics import format_stats
from ranking import rank_docs


def parse_id(token):
    value = parse_uint(token)
    if value is None or value <= 0:
        return None
    return value


def dispatch(workspace, history, line):
    head = split_head(line, 1)
    if head is None:
        return "ERR CMD"
    command = head[0][0]
    if command == "OPEN":
        fields = fixed_fields(line, 3)
        if fields is None:
            return "ERR ARG"
        doc_id = parse_id(fields[1])
        if doc_id is None:
            return "ERR ID"
        return command_open(workspace, history, doc_id, fields[2])
    if command == "WRITE":
        head = split_head(line, 3)
        if head is None:
            return "ERR ARG"
        fields, text = head
        doc_id = parse_id(fields[1])
        if doc_id is None:
            return "ERR ID"
        pos = parse_uint(fields[2])
        if pos is None:
            return "ERR ARG"
        return command_write(workspace, history, doc_id, pos, text)
    if command == "ERASE":
        fields = fixed_fields(line, 3)
        if fields is None:
            return "ERR ARG"
        doc_id = parse_id(fields[1])
        if doc_id is None:
            return "ERR ID"
        pos = parse_uint(fields[2])
        if pos is None:
            return "ERR ARG"
        return command_erase(workspace, history, doc_id, pos)
    if command == "REPLACE":
        fields = fixed_fields(line, 6)
        if fields is None:
            return "ERR ARG"
        doc_id = parse_id(fields[1])
        if doc_id is None:
            return "ERR ID"
        start = parse_uint(fields[2])
        end = parse_uint(fields[3])
        if start is None or end is None:
            return "ERR ARG"
        return command_replace(workspace, history, doc_id, start, end, fields[4], fields[5])
    if command == "SEARCH":
        fields = fixed_fields(line, 3)
        if fields is None:
            return "ERR ARG"
        doc_id = parse_id(fields[1])
        if doc_id is None:
            return "ERR ID"
        doc = find_doc(workspace, doc_id)
        if doc is None:
            return "ERR NOENT"
        if fields[2] == "":
            return "ERR EMPTY"
        total, row, col = search_doc(doc, fields[2])
        return "OK SEARCH %d %d %d %d" % (doc_id, total, row, col)
    if command == "STATS":
        fields = fixed_fields(line, 2)
        if fields is None:
            return "ERR ARG"
        doc_id = parse_id(fields[1])
        if doc_id is None:
            return "ERR ID"
        doc = find_doc(workspace, doc_id)
        if doc is None:
            return "ERR NOENT"
        return format_stats(doc)
    if command == "RANK":
        fields = fixed_fields(line, 2)
        if fields is None:
            return "ERR ARG"
        limit = parse_uint(fields[1])
        if limit is None or limit <= 0:
            return "ERR RANK"
        rows = rank_docs(workspace, limit)
        output = ["OK RANK %d" % len(rows)]
        for score, doc_id, title in rows:
            output.append("%d %d %s" % (doc_id, score, title))
        return "\n".join(output)
    if command == "UNDO":
        fields = fixed_fields(line, 2)
        if fields is None:
            return "ERR ARG"
        steps = parse_uint(fields[1])
        if steps is None or steps <= 0:
            return "ERR ARG"
        if history_depth(history) == 0:
            return "ERR UNDO"
        done = undo(workspace, history, steps)
        return "OK UNDO %d" % done
    return "ERR CMD"


def run_engine():
    workspace = Workspace()
    history = History()
    for raw in sys.stdin:
        line = strip_eol(raw)
        if line_blank(line):
            continue
        head = split_head(line, 1)
        if head is not None and head[0][0] == "QUIT":
            if fixed_fields(line, 1) is None:
                print("ERR ARG")
                continue
            break
        result = dispatch(workspace, history, line)
        if result:
            print(result)


if __name__ == "__main__":
    run_engine()
