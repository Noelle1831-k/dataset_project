"""State transitions: create, edit, retag, delete and device synchronisation."""

import parser
import query
import store as store_mod


def handle_create(st, hist, argv):
    if len(argv) != 4:
        return ["ERR ARG"]
    nid, title, body, tag = argv
    if not parser.valid_ident(nid, 16):
        return ["ERR ARG"]
    if not parser.valid_token(title, 24) or not parser.valid_token(body, 64):
        return ["ERR ARG"]
    if not parser.valid_ident(tag, 16):
        return ["ERR ARG"]
    if store_mod.find_note(st, nid) is not None:
        return ["ERR EXISTS"]
    if st.live_count() >= store_mod.MAX_NOTES:
        return ["ERR CAP"]
    hist.push(st)
    stamp = st.next_seq()
    st.put(store_mod.Note(nid, title, body, tag, stamp))
    st.bump("create", 1)
    return ["OK CREATE %s %d" % (nid, 1)]


def handle_edit(st, hist, argv):
    if len(argv) != 2:
        return ["ERR ARG"]
    nid, body = argv
    if not parser.valid_ident(nid, 16) or not parser.valid_token(body, 64):
        return ["ERR ARG"]
    note = store_mod.find_note(st, nid)
    if note is None:
        return ["ERR NOTFOUND"]
    hist.push(st)
    note.body = body
    note.record(body)
    note.rev += 1
    note.mod_seq = st.next_seq()
    st.bump("edit", 1)
    return ["OK EDIT %s %d" % (nid, note.rev)]


def handle_tag(st, hist, argv):
    if len(argv) != 2:
        return ["ERR ARG"]
    nid, tag = argv
    if not parser.valid_ident(nid, 16) or not parser.valid_ident(tag, 16):
        return ["ERR ARG"]
    note = store_mod.find_note(st, nid)
    if note is None:
        return ["ERR NOTFOUND"]
    hist.push(st)
    note.tag = tag
    note.rev += 1
    note.mod_seq = st.next_seq()
    st.bump("tag", 1)
    return ["OK TAG %s %d" % (nid, note.rev)]


def handle_del(st, hist, argv):
    if len(argv) != 1:
        return ["ERR ARG"]
    nid = argv[0]
    if not parser.valid_ident(nid, 16):
        return ["ERR ARG"]
    if st.get(nid) is None:
        return ["ERR NOTFOUND"]
    hist.push(st)
    st.remove(nid)
    st.bump("del", 1)
    return ["OK DEL %s" % nid]


def handle_sync(st, argv):
    if len(argv) != 1:
        return ["ERR ARG"]
    device = argv[0]
    if not parser.valid_ident(device, 16):
        return ["ERR ARG"]
    if device not in st.devices:
        if len(st.devices) >= store_mod.MAX_DEVICES:
            return ["ERR CAP"]
        st.devices[device] = 0
    cursor = st.devices[device]
    pending = query.pending_for_device(st, cursor)
    out = []
    count = 0
    for note in pending:
        if note.mod_seq <= cursor:
            continue
        out.append("SYNC %s %d" % (note.id, note.rev))
        count += 1
        cursor = note.mod_seq
    st.devices[device] = st.seq
    st.bump("sync", 1)
    st.bump("synced", count)
    out.append("SYNC END %d" % count)
    return out
