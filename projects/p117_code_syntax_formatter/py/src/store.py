"""Style profiles, code buffers and registry operations."""

import parser

MAX_STYLES = 32
MAX_BUFFERS = 64
MAX_LINES = 400


class Style:
    def __init__(self, sid, indent, maxwidth, brace):
        self.sid = sid
        self.indent = indent
        self.maxwidth = maxwidth
        self.brace = brace


class Buffer:
    def __init__(self, bid, sid, lang):
        self.bid = bid
        self.sid = sid
        self.lang = lang
        self.lines = []
        self.rev = 0
        self.stack = []


class Engine:
    def __init__(self):
        self.styles = {}
        self.buffers = {}


def define_style(e, sid, indent, maxwidth, brace):
    """Create a style profile; ids are unique and ranges checked."""
    if not parser.valid_id(sid):
        return (False, "BAD_ID")
    if not parser.valid_brace(brace):
        return (False, "BAD_BRACE")
    if indent < 1 or indent > 8 or maxwidth < 20 or maxwidth > 200:
        return (False, "RANGE")
    if sid in e.styles:
        return (False, "DUP_STYLE")
    if len(e.styles) >= MAX_STYLES:
        return (False, "LIMIT")
    e.styles[sid] = Style(sid, indent, maxwidth, brace)
    return (True, "")


def load_buffer(e, bid, sid, lang):
    """Create an empty buffer bound to an existing style."""
    if not parser.valid_id(bid):
        return (False, "BAD_ID")
    if not parser.valid_lang(lang):
        return (False, "BAD_LANG")
    if len(e.buffers) >= MAX_BUFFERS:
        return (False, "LIMIT")
    if bid in e.buffers:
        return (False, "DUP_BUF")
    st = e.styles.get(sid)
    if st is None:
        return (False, "NO_STYLE")
    e.buffers[bid] = Buffer(bid, st.sid, lang)
    return (True, "")


def get_buffer(e, bid):
    return e.buffers.get(bid)


def get_style(e, sid):
    return e.styles.get(sid)


def style_of(e, b):
    return e.styles.get(b.sid)


def total_chars(b):
    total = 0
    for line in b.lines:
        total += len(line)
    return total
