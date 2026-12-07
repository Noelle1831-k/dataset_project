"""Undo stack and version-control commands (HIST / RESTORE / UNDO)."""

import parser
import store as store_mod


class History:
    """Bounded stack of whole-state snapshots captured before each mutation."""

    def __init__(self):
        self.frames = []

    def push(self, st):
        self.frames.append(st.snapshot())
        while len(self.frames) > store_mod.UNDO_CAP:
            self.frames.pop(0)

    def pop(self):
        if len(self.frames) == 0:
            return None
        return self.frames.pop()

    def depth(self):
        return len(self.frames)


def handle_hist(st, argv):
    if len(argv) != 1:
        return ["ERR ARG"]
    nid = argv[0]
    if not parser.valid_ident(nid, 16):
        return ["ERR ARG"]
    note = store_mod.find_note(st, nid)
    if note is None:
        return ["ERR NOTFOUND"]
    out = []
    for seq, body in note.versions:
        out.append("VER %d %s" % (seq, body))
    out.append("HIST %s %d" % (nid, len(note.versions)))
    return out


def handle_restore(st, hist, argv):
    if len(argv) != 2:
        return ["ERR ARG"]
    nid, raw_seq = argv
    if not parser.valid_ident(nid, 16):
        return ["ERR ARG"]
    seq = parser.parse_uint(raw_seq, 1000000)
    if seq is None:
        return ["ERR ARG"]
    note = store_mod.find_note(st, nid)
    if note is None:
        return ["ERR NOTFOUND"]
    body = note.find_version(seq)
    if body is None:
        return ["ERR NOVER"]
    hist.push(st)
    note.body = body
    note.record(body)
    note.rev += 1
    note.mod_seq = st.next_seq()
    st.bump("restore", 1)
    return ["OK RESTORE %s %d" % (nid, note.rev)]


def handle_undo(st, hist, argv):
    if len(argv) != 0:
        return ["ERR ARG"]
    snap = hist.pop()
    if snap is None:
        return ["ERR NOUNDO"]
    st.restore_snapshot(snap)
    return ["OK UNDO %d" % st.live_count()]
