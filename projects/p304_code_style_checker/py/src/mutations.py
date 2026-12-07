import parser
from history import History
from store import CodeFile

ADD_ARITY = 7
UPDATE_ARITY = 6


def _range_fields(values, specs):
    parsed = []
    for text, limits in zip(values, specs):
        low, high = limits
        number = parser.parse_int(text, low, high)
        if number is None:
            return None
        parsed.append(number)
    return parsed


def add_file(store, history, args):
    if parser.parse_tail(args, ADD_ARITY) is None:
        return "ERR PARSE"
    file_id = args[0]
    if not parser.valid_id(file_id):
        return "ERR ARG"
    lang = parser.parse_lang(args[1])
    metrics = _range_fields(args[2:], [(1, 100000), (0, 16), (0, 50), (0, 100), (0, 99)])
    if lang is None or metrics is None:
        return "ERR ARG"
    if store.contains(file_id):
        return "ERR DUP"
    record = CodeFile(file_id, lang, metrics[0], metrics[1], metrics[2], metrics[3], metrics[4])
    if not store.add(record):
        return "ERR CAP"
    history.record("add", file_id, None)
    return "OK ADD " + file_id


def update_file(store, history, args):
    if parser.parse_tail(args, UPDATE_ARITY) is None:
        return "ERR PARSE"
    file_id = args[0]
    if not parser.valid_id(file_id):
        return "ERR ARG"
    record = store.get(file_id)
    if record is None:
        return "ERR NOTFOUND"
    metrics = _range_fields(args[1:], [(1, 100000), (0, 16), (0, 50), (0, 100), (0, 99)])
    if metrics is None:
        return "ERR ARG"
    before = record.clone()
    record.restore((record.lang, metrics[0], metrics[1], metrics[2], metrics[3], metrics[4]))
    history.record("update", file_id, before)
    return "OK UPDATE " + file_id


def delete_file(store, history, args):
    if parser.parse_tail(args, 1) is None:
        return "ERR PARSE"
    file_id = args[0]
    if not parser.valid_id(file_id):
        return "ERR ARG"
    record = store.get(file_id)
    if record is None:
        return "ERR NOTFOUND"
    before = record.clone()
    store.remove(file_id)
    history.record("del", file_id, before)
    return "OK DEL " + file_id
