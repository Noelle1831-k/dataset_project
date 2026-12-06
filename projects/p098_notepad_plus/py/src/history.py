from store import clone_doc, find_doc, put_doc, remove_doc


class History:
    __slots__ = ("entries",)

    def __init__(self):
        self.entries = []


def record(workspace, history, doc_id):
    doc = find_doc(workspace, doc_id)
    snapshot = clone_doc(doc) if doc is not None else None
    history.entries.append((doc_id, doc is not None, snapshot))


def undo(workspace, history, steps):
    undone = 0
    while undone < steps and history.entries:
        doc_id, existed, snapshot = history.entries.pop()
        remove_doc(workspace, doc_id)
        if existed:
            put_doc(workspace, clone_doc(snapshot))
        undone += 1
    return undone


def history_depth(history):
    return len(history.entries)
