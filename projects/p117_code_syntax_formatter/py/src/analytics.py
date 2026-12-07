"""Lint issue detection, listing rows and aggregate statistics."""

import store


def issues(b, style):
    """Return [(lineNo, CODE)] ordered by line then code."""
    found = []
    for idx in range(len(b.lines)):
        line = b.lines[idx]
        if line.strip() == "":
            continue
        codes = []
        if "\t" in line:
            codes.append("TABS")
        if line != line.rstrip(" \t"):
            codes.append("TRAILING")
        if len(line) > style.maxwidth:
            codes.append("LONG")
        lead = len(line) - len(line.lstrip(" "))
        if lead > 0 and lead % style.indent != 0:
            codes.append("INDENT")
        trimmed = line.strip()
        if style.brace == "allman":
            if trimmed != "{" and trimmed.endswith("{"):
                codes.append("BRACE")
        elif trimmed == "{":
            codes.append("BRACE")
        for code in sorted(codes):
            found.append((idx + 1, code))
    return found


def issue_count(e, b):
    style = store.style_of(e, b)
    if style is None:
        return 0
    return len(issues(b, style))


def build_rows(e, buffers):
    """Enrich buffers with the metrics used by LIST and ranking."""
    rows = []
    for b in buffers:
        rows.append({
            "buf": b,
            "lines": len(b.lines),
            "chars": store.total_chars(b),
            "issues": issue_count(e, b),
        })
    return rows


def stats(e):
    """Aggregate counts plus integer floor mean/median and maximum."""
    buffers = len(e.buffers)
    styles = len(e.styles)
    lines = 0
    chars = 0
    sizes = []
    for b in e.buffers.values():
        n = len(b.lines)
        lines += n
        chars += store.total_chars(b)
        sizes.append(n)
    sizes.sort()
    if buffers == 0:
        mean = 0
        median = 0
        biggest = 0
    else:
        mean = lines // buffers
        biggest = sizes[-1]
        half = buffers // 2
        if buffers % 2 == 1:
            median = sizes[half]
        else:
            median = (sizes[half - 1] + sizes[half]) // 2
    return (buffers, styles, lines, chars, mean, median, biggest)
