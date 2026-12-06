from store import doc_ids, find_doc


def score_parts(doc):
    chars = sum(len(line) for line in doc.lines)
    words = sum(len(line.split()) for line in doc.lines)
    indent = sum(1 for line in doc.lines if line and line[0] in " \t")
    empty = sum(1 for line in doc.lines if not line)
    return chars, words, indent, empty


def score_doc(doc):
    chars, words, indent, empty = score_parts(doc)
    base = 5 * chars + 20 * len(doc.lines) + 7 * words
    return base + 3 * indent + 11 * empty


def rank_key(row):
    return -row[0], row[1]


def rank_docs(workspace, limit):
    entries = []
    for doc_id in doc_ids(workspace):
        doc = find_doc(workspace, doc_id)
        entries.append((score_doc(doc), doc_id, doc.title))
    entries.sort(key=rank_key)
    return entries[:limit]
