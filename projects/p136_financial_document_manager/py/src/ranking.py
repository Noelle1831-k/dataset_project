from parser import parse_type_or_all, valid_k


def rank_key(doc):
    return (-doc.amount, doc.due, doc.id)


def top_documents(store, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    k = valid_k(args[0])
    if k is None:
        return ["ERR ARG"]
    dtype = parse_type_or_all(args[1])
    if dtype is None:
        return ["ERR ARG"]
    selected = []
    for doc in store.docs:
        if dtype == "ALL" or doc.dtype == dtype:
            selected.append(doc)
    selected.sort(key=rank_key)
    limit = k if k < len(selected) else len(selected)
    result = ["OK TOP %d" % limit]
    index = 0
    while index < limit:
        result.append(selected[index].line())
        index += 1
    return result
