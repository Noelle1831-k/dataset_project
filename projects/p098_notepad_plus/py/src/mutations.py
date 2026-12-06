from history import record
from query import replace_all
from store import Doc, delete_line, find_doc, put_doc, write_line


def command_open(workspace, history, doc_id, title):
    if doc_id <= 0:
        return "ERR ID"
    if find_doc(workspace, doc_id) is not None:
        return "ERR EXISTS"
    record(workspace, history, doc_id)
    put_doc(workspace, Doc(doc_id, title))
    return "OK OPEN %d %s" % (doc_id, title)


def command_write(workspace, history, doc_id, pos, text):
    doc = find_doc(workspace, doc_id)
    if doc is None:
        return "ERR NOENT"
    count = len(doc.lines)
    if pos > count:
        return "ERR RANGE"
    record(workspace, history, doc_id)
    count = write_line(doc, pos, text)
    return "OK WRITE %d %d %d" % (doc_id, pos, count)


def command_erase(workspace, history, doc_id, pos):
    doc = find_doc(workspace, doc_id)
    if doc is None:
        return "ERR NOENT"
    if pos >= len(doc.lines):
        return "ERR RANGE"
    record(workspace, history, doc_id)
    count = delete_line(doc, pos)
    return "OK ERASE %d %d %d" % (doc_id, pos, count)


def command_replace(workspace, history, doc_id, start, end, needle, replacement):
    doc = find_doc(workspace, doc_id)
    if doc is None:
        return "ERR NOENT"
    if start > end or end >= len(doc.lines):
        return "ERR RANGE"
    if needle == "":
        return "ERR EMPTY"
    record(workspace, history, doc_id)
    total = 0
    for index in range(start, end + 1):
        text, hits = replace_all(doc.lines[index], needle, replacement)
        doc.lines[index] = text
        total += hits
    return "OK REPLACE %d %d" % (doc_id, total)
