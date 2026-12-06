class Doc:
    __slots__ = ("doc_id", "title", "lines")

    def __init__(self, doc_id, title, lines=None):
        self.doc_id = doc_id
        self.title = title
        self.lines = [] if lines is None else lines


class Workspace:
    __slots__ = ("docs",)

    def __init__(self):
        self.docs = {}


def find_doc(workspace, doc_id):
    return workspace.docs.get(doc_id)


def put_doc(workspace, doc):
    workspace.docs[doc.doc_id] = doc


def remove_doc(workspace, doc_id):
    if doc_id in workspace.docs:
        del workspace.docs[doc_id]
        return True
    return False


def clone_doc(doc):
    return Doc(doc.doc_id, doc.title, list(doc.lines))


def write_line(doc, pos, text):
    if pos < len(doc.lines):
        doc.lines[pos] = text
    else:
        doc.lines.append(text)
    return len(doc.lines)


def delete_line(doc, pos):
    del doc.lines[pos]
    return len(doc.lines)


def doc_ids(workspace):
    return sorted(workspace.docs.keys())
