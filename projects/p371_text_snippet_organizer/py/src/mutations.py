"""Create, update, retag and delete transitions with guard checks."""

import history
import parser
import store


def op_add(st, hist, args):
    if len(args) < 6:
        return ["ERR SYNTAX"]
    sid = args[0]
    tag = args[1]
    lang = args[2]
    chars = parser.parse_int(args[3])
    score = parser.parse_int(args[4])
    desc = " ".join(args[5:])
    if not parser.valid_id(sid) or not parser.valid_tag(tag) or not parser.valid_lang(lang):
        return ["ERR ARG"]
    if not parser.in_range(chars, 0, 1000000) or not parser.in_range(score, 0, 10000):
        return ["ERR ARG"]
    if not parser.valid_text(desc, store.MAX_DESC_LEN):
        return ["ERR ARG"]
    if store.get_item(st, sid) is not None:
        return ["ERR DUP"]
    if store.is_full(st):
        return ["ERR FULL"]
    history.record(hist, "ADD", sid, None)
    item = store.make_item(sid, tag, lang, chars, score, desc)
    store.put_item(st, item)
    return ["OK ADD " + sid + " " + str(store.snippet_count(st))]


def op_upd(st, hist, args):
    if len(args) < 4:
        return ["ERR SYNTAX"]
    sid = args[0]
    chars = parser.parse_int(args[1])
    score = parser.parse_int(args[2])
    desc = " ".join(args[3:])
    if not parser.valid_id(sid):
        return ["ERR ARG"]
    if not parser.in_range(chars, 0, 1000000) or not parser.in_range(score, 0, 10000):
        return ["ERR ARG"]
    if not parser.valid_text(desc, store.MAX_DESC_LEN):
        return ["ERR ARG"]
    item = store.get_item(st, sid)
    if item is None:
        return ["ERR NOTFOUND"]
    history.record(hist, "UPD", sid, item)
    item["chars"] = chars
    item["score"] = score
    item["desc"] = desc
    return ["OK UPD " + sid + " " + str(score)]


def op_retag(st, hist, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    sid = args[0]
    tag = args[1]
    if not parser.valid_id(sid) or not parser.valid_tag(tag):
        return ["ERR ARG"]
    item = store.get_item(st, sid)
    if item is None:
        return ["ERR NOTFOUND"]
    history.record(hist, "RETAG", sid, item)
    item["tag"] = tag
    return ["OK RETAG " + sid + " " + tag]


def op_del(st, hist, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    sid = args[0]
    if not parser.valid_id(sid):
        return ["ERR ARG"]
    item = store.get_item(st, sid)
    if item is None:
        return ["ERR NOTFOUND"]
    history.record(hist, "DEL", sid, item)
    store.drop_item(st, sid)
    return ["OK DEL " + sid + " " + str(store.snippet_count(st))]
