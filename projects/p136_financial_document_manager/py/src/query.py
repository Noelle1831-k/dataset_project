from parser import parse_type_or_all


def matches_type(doc, dtype):
    return dtype == "ALL" or doc.dtype == dtype


def matches_status(doc, status):
    if status == "ALL":
        return True
    return doc.status() == status


def select_documents(store, dtype, status):
    selected = []
    for doc in store.docs:
        if not matches_type(doc, dtype):
            continue
        if not matches_status(doc, status):
            continue
        selected.append(doc)
    selected.sort(key=lambda doc: doc.id)
    return selected


def list_documents(store, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    dtype = parse_type_or_all(args[0])
    if dtype is None:
        return ["ERR ARG"]
    status = args[1]
    if status not in ("ALL", "ACTIVE", "EXPIRED"):
        return ["ERR ARG"]
    rows = select_documents(store, dtype, status)
    result = ["OK LIST %d" % len(rows)]
    for doc in rows:
        result.append(doc.line())
    return result
