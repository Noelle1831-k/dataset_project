from parser import valid_amount, valid_date, valid_id, valid_tag, parse_type
from store import Document


def add_document(store, history, args):
    if len(args) != 5:
        return "ERR SYNTAX"
    doc_id, dtype, amount_tok, due_tok, tag = args
    if not valid_id(doc_id):
        return "ERR ARG"
    parsed_type = parse_type(dtype)
    if parsed_type is None:
        return "ERR ARG"
    amount = valid_amount(amount_tok)
    if amount is None:
        return "ERR ARG"
    if not valid_date(due_tok):
        return "ERR ARG"
    if not valid_tag(tag):
        return "ERR ARG"
    if store.contains(doc_id):
        return "ERR DUP"
    due = int(due_tok)
    history.record(store, "ADD", doc_id)
    store.add(Document(doc_id, parsed_type, amount, due, tag))
    return "OK ADD " + doc_id


def update_document(store, history, args):
    if len(args) != 4:
        return "ERR SYNTAX"
    doc_id, amount_tok, due_tok, tag = args
    if not valid_id(doc_id):
        return "ERR ARG"
    amount = valid_amount(amount_tok)
    if amount is None:
        return "ERR ARG"
    if not valid_date(due_tok):
        return "ERR ARG"
    if not valid_tag(tag):
        return "ERR ARG"
    doc = store.get(doc_id)
    if doc is None:
        return "ERR NOTFOUND"
    history.record(store, "UPDATE", doc_id)
    doc.amount = amount
    doc.due = int(due_tok)
    doc.tag = tag
    return "OK UPDATE " + doc_id


def delete_document(store, history, args):
    if len(args) != 1:
        return "ERR SYNTAX"
    doc_id = args[0]
    if not valid_id(doc_id):
        return "ERR ARG"
    index = store.find(doc_id)
    if index < 0:
        return "ERR NOTFOUND"
    history.record(store, "DELETE", doc_id)
    store.remove_at(index)
    return "OK DELETE " + doc_id
