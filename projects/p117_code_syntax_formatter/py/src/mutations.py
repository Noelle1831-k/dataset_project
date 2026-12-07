"""Buffer mutations: append raw lines and run the formatting pipeline."""

import parser
import history
import store


def append_line(e, bid, text):
    """Append one verbatim source line (undo snapshot recorded)."""
    b = store.get_buffer(e, bid)
    if b is None:
        return (False, "NO_BUF", 0)
    if text == "":
        return (False, "EMPTY_TEXT", 0)
    if len(b.lines) >= store.MAX_LINES:
        return (False, "LIMIT", 0)
    history.push(b)
    b.lines.append(text)
    b.rev += 1
    return (True, "", len(b.lines))


def space_of(style, depth):
    out = []
    count = style.indent * depth
    while count > 0:
        out.append(" ")
        count -= 1
    return "".join(out)


def wrap_line(style, depth, text):
    """Greedy wrap at the last fitting space, continuation indented deeper."""
    prefix = space_of(style, depth)
    cont = space_of(style, depth + 1)
    out = []
    cur = text
    pre = prefix
    guard = 0
    while len(pre) + len(cur) > style.maxwidth and guard < 64:
        room = style.maxwidth - len(pre)
        if room <= 0:
            break
        cut = cur.rfind(" ", 0, room + 1)
        if cut <= 0:
            break
        out.append(pre + cur[:cut])
        cur = cur[cut + 1:]
        while cur[:1] == " ":
            cur = cur[1:]
        pre = cont
        guard += 1
    out.append(pre + cur)
    return out


def shape_line(style, depth, text):
    """Split closers/braces and return (new depth, [(depth, text), ...])."""
    close = 0
    while close < len(text) and text[close] == "}":
        close += 1
    if close > 0:
        depth = max(0, depth - close)
    rest = text[close:].strip()
    units = []
    if close > 0 and rest != "" and style.brace == "allman":
        units.append((depth, "}" * close))
        units.append((depth, rest))
    else:
        body = "}" * close
        if rest != "":
            body = body + " " + rest if body else rest
        units.append((depth, body))
    shaped = []
    for d, t in units:
        if style.brace == "allman" and t != "{" and t.endswith("{"):
            head = t[:-1].strip()
            if head != "":
                shaped.append((d, head))
            shaped.append((d, "{"))
        else:
            shaped.append((d, t))
    opens, closes = parser.count_braces(text)
    depth = max(0, depth + opens - (closes - close))
    return depth, shaped


def format_buffer(e, bid):
    """Format every raw line, replacing the buffer contents atomically."""
    b = store.get_buffer(e, bid)
    if b is None:
        return (False, "NO_BUF", 0, 0)
    style = store.style_of(e, b)
    if style is None:
        return (False, "NO_STYLE", 0, 0)
    history.push(b)
    out = []
    depth = 0
    pending_blank = 0
    for raw in b.lines:
        text = parser.collapse_ws(raw)
        if text == "":
            if out:
                pending_blank = 1
            continue
        if pending_blank:
            out.append("")
            pending_blank = 0
        depth, shaped = shape_line(style, depth, text)
        for d, t in shaped:
            if style.brace == "knr" and t == "{" and out and out[-1] != "":
                merged = out[-1] + " {"
                if len(merged) <= style.maxwidth:
                    out[-1] = merged
                    continue
            for line in wrap_line(style, d, t):
                out.append(line)
    while out and out[-1] == "":
        out.pop()
    b.lines = out
    b.rev += 1
    chars = store.total_chars(b)
    return (True, "", len(b.lines), chars)
