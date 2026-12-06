"""Command router and stdin -> stdout execution loop."""

import sys

from parser import tokenize, is_id, is_word, is_lang, is_group, is_tense, is_person, parse_int, is_key
from store import Store
from mutations import add_verb, set_field, set_override, delete_verb
from history import History
from query import select, resolve_form
from ranking import rank_verbs
from analytics import render


def cmd_add(store, history, args):
    if len(args) != 5:
        return ["ERR SYNTAX"]
    vid, lang, inf, group, stem = args[0], args[1], args[2], args[3], args[4]
    if not is_id(vid):
        return ["ERR ID"]
    if not is_lang(lang):
        return ["ERR LANG"]
    if not is_word(inf, 2, 24):
        return ["ERR WORD"]
    if not is_group(group):
        return ["ERR GROUP"]
    if not is_word(stem, 1, 24):
        return ["ERR WORD"]
    err, entry = add_verb(store, vid, lang, inf, group, stem)
    if err is not None:
        return [err]
    history.record(entry)
    return ["OK ADD " + vid]


def cmd_set(store, history, args):
    if len(args) != 3:
        return ["ERR SYNTAX"]
    vid, key, value = args[0], args[1], args[2]
    if not is_id(vid):
        return ["ERR ID"]
    if not is_key(key):
        return ["ERR KEY"]
    if key == "group":
        if not is_group(value):
            return ["ERR GROUP"]
    elif key == "inf":
        if not is_word(value, 2, 24):
            return ["ERR WORD"]
    else:
        if not is_word(value, 1, 24):
            return ["ERR WORD"]
    err, entry = set_field(store, vid, key, value)
    if err is not None:
        return [err]
    history.record(entry)
    return ["OK SET %s %s" % (vid, key)]


def cmd_ovr(store, history, args):
    if len(args) != 4:
        return ["ERR SYNTAX"]
    vid, tense, person, form = args[0], args[1], args[2], args[3]
    if not is_id(vid):
        return ["ERR ID"]
    if not is_tense(tense):
        return ["ERR TENSE"]
    if not is_person(person):
        return ["ERR PERSON"]
    if not is_word(form, 1, 24):
        return ["ERR WORD"]
    err, entry = set_override(store, vid, tense, person, form)
    if err is not None:
        return [err]
    history.record(entry)
    return ["OK OVR %s %s %s" % (vid, tense, person)]


def cmd_del(store, history, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    vid = args[0]
    if not is_id(vid):
        return ["ERR ID"]
    err, entry = delete_verb(store, vid)
    if err is not None:
        return [err]
    history.record(entry)
    return ["OK DEL " + vid]


def cmd_undo(store, history, args):
    if len(args) != 0:
        return ["ERR SYNTAX"]
    entry = history.undo(store)
    if entry is None:
        return ["ERR NO_UNDO"]
    return ["OK UNDO %s %s" % (entry["op"], entry["id"])]


def cmd_conj(store, history, args):
    if len(args) != 3:
        return ["ERR SYNTAX"]
    vid, tense, person = args[0], args[1], args[2]
    if not is_id(vid):
        return ["ERR ID"]
    if not is_tense(tense):
        return ["ERR TENSE"]
    if not is_person(person):
        return ["ERR PERSON"]
    verb = store.get(vid)
    if verb is None:
        return ["ERR NOTFOUND"]
    form = resolve_form(verb, tense, person)
    if form is None:
        return ["ERR ARG"]
    return ["FORM %s %s %s %s" % (vid, tense, person, form)]


def cmd_list(store, history, args):
    if len(args) < 2 or len(args) > 3:
        return ["ERR SYNTAX"]
    lang, group = args[0], args[1]
    if lang != "*" and not is_lang(lang):
        return ["ERR LANG"]
    if group != "*" and not is_group(group):
        return ["ERR GROUP"]
    prefix = ""
    if len(args) == 3:
        prefix = args[2]
        if not is_word(prefix, 1, 24):
            return ["ERR WORD"]
    rows = select(store, lang, group, prefix)
    lines = ["COUNT %d" % len(rows)]
    for verb in rows:
        lines.append("%s %s %s %s %s" % (verb.vid, verb.lang, verb.inf, verb.group, verb.stem))
    return lines


def cmd_rank(store, history, args):
    if len(args) != 3:
        return ["ERR SYNTAX"]
    tense, person = args[0], args[1]
    if not is_tense(tense):
        return ["ERR TENSE"]
    if not is_person(person):
        return ["ERR PERSON"]
    k = parse_int(args[2], 1, 100)
    if k is None:
        return ["ERR ARG"]
    rows = rank_verbs(store, tense, person, k)
    lines = ["RANKED %d" % len(rows)]
    pos = 1
    for vid, score, form in rows:
        lines.append("%d %s %d %s" % (pos, vid, score, form))
        pos += 1
    return lines


def cmd_stats(store, history, args):
    if len(args) > 1:
        return ["ERR SYNTAX"]
    lang = "*"
    if len(args) == 1:
        lang = args[0]
        if lang != "*" and not is_lang(lang):
            return ["ERR LANG"]
    return render(store, lang)


ROUTES = {
    "ADD": cmd_add,
    "SET": cmd_set,
    "OVR": cmd_ovr,
    "DEL": cmd_del,
    "UNDO": cmd_undo,
    "CONJ": cmd_conj,
    "LIST": cmd_list,
    "RANK": cmd_rank,
    "STATS": cmd_stats,
}


def dispatch(store, history, tokens):
    handler = ROUTES.get(tokens[0])
    if handler is None:
        return ["ERR SYNTAX"]
    return handler(store, history, tokens[1:])


def run(stream):
    store = Store()
    history = History()
    for raw in stream:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        for line in dispatch(store, history, tokens):
            print(line)
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
