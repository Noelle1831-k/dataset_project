"""Filtering, listing, search and the code formatter/highlighter."""

from parser import render_title

KEYWORDS = {
    "py": set("def return import for in if else elif while class None True False not with".split()),
    "js": set("const let var function return if else for while class new typeof null true false".split()),
    "cpp": set("int return if else for while class struct const void using namespace std true false auto".split()),
    "c": set("int return if else for while struct const void char unsigned long static true false".split()),
    "go": set("func return if else for range var const type struct package import map true false".split()),
    "rs": set("fn let mut return if else for while struct impl match use pub true false".split()),
    "java": set("public private static void class int return if else for while new true false".split()),
    "sh": set("if then else fi for do done echo exit while".split()),
}

COMMENT = {"py": "#", "sh": "#", "js": "//", "cpp": "//", "c": "//",
           "go": "//", "rs": "//", "java": "//"}


def list_rows(store, lang):
    """Deterministic listing sorted by identifier."""
    result = []
    for sid in sorted(store.ids()):
        snippet = store.get(sid)
        if lang != "*" and snippet.lang != lang:
            continue
        tag_text = ",".join(snippet.tags) if snippet.tags else "-"
        result.append((sid, snippet.lang, snippet.line_count(), tag_text,
                       render_title(snippet.title)))
    return result


def search_rows(store, term):
    """Case-insensitive match over title, tags and body text."""
    needle = term.lower()
    result = []
    for sid in sorted(store.ids()):
        snippet = store.get(sid)
        hit = needle in render_title(snippet.title).lower()
        if not hit:
            for tag in snippet.tags:
                if needle in tag:
                    hit = True
                    break
        if not hit:
            for line in snippet.body:
                if needle in line.lower():
                    hit = True
                    break
        if hit:
            result.append((sid, snippet.lang, render_title(snippet.title)))
    return result


def expand_tabs(line):
    out = []
    col = 0
    for ch in line:
        if ch == "\t":
            pad = 4 - (col % 4)
            out.append(" " * pad)
            col += pad
        else:
            out.append(ch)
            col += 1
    return "".join(out)


def wrap_line(line, width):
    """Greedy word wrap that keeps the original indent on continuations."""
    if width <= 0 or len(line) <= width:
        return [line]
    lead = len(line) - len(line.lstrip(" "))
    cont = " " * (lead + 4)
    chunks = []
    rest = line
    while len(rest) > width:
        cut = rest.rfind(" ", 0, width + 1)
        if cut < 1:
            cut = width
        head = rest[:cut].rstrip()
        tail = rest[cut:].lstrip()
        if not tail:
            if head:
                chunks.append(head)
            rest = ""
            break
        if not head:
            rest = tail
            continue
        chunks.append(head)
        rest = cont + tail
    if rest.strip():
        chunks.append(rest.rstrip())
    return chunks


def highlight(line, lang):
    """Lexical marker pass: [[kw]] <<str>> ((num)) {#cmt#}."""
    marks = KEYWORDS.get(lang, set())
    comment = COMMENT.get(lang, "#")
    out = []
    i = 0
    n = len(line)
    while i < n:
        ch = line[i]
        if comment == "#" and ch == "#":
            out.append("{#" + line[i:] + "#}")
            break
        if comment == "//" and ch == "/" and i + 1 < n and line[i + 1] == "/":
            out.append("{#" + line[i:] + "#}")
            break
        if ch == '"' or ch == "'":
            j = line.find(ch, i + 1)
            if j < 0:
                j = n - 1
            out.append("<<" + line[i:j + 1] + ">>")
            i = j + 1
            continue
        if ch.isdigit():
            j = i
            while j < n and (line[j].isdigit() or line[j] == "."):
                j += 1
            out.append("((" + line[i:j] + "))")
            i = j
            continue
        if ch.isalpha() or ch == "_":
            j = i
            while j < n and (line[j].isalnum() or line[j] == "_"):
                j += 1
            word = line[i:j]
            if word in marks:
                out.append("[[" + word + "]]")
            else:
                out.append(word)
            i = j
            continue
        out.append(ch)
        i += 1
    return "".join(out)


def format_body(snippet, width, mode):
    """Return the formatted body lines in protocol order."""
    out = []
    blank_run = 0
    for raw in snippet.body:
        line = expand_tabs(raw).rstrip()
        if not line:
            blank_run += 1
            if blank_run > 1:
                continue
        else:
            blank_run = 0
        for chunk in wrap_line(line, width):
            out.append(chunk)
    while out and not out[-1].strip():
        out.pop()
    if mode == "hl":
        return [highlight(line, snippet.lang) for line in out]
    return out
