"""Static analysis rules applied to review entry text."""

import re

from models import DEEP_NEST_LIMIT, FORBIDDEN, GROUP_LIMIT, ID_CEILING, LONG_LINE_LIMIT, Report, Violation

GROUP_RE = re.compile(r"GRP-(\d+)-(\d+)")
NAME_RE = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")
LOWER_RE = re.compile(r"[a-z]")
ALNUM_RE = re.compile(r"^[A-Za-z0-9]+$")
WORD_RE = re.compile(r"[^\x20\x09\x0b\x0c\x0d]+")


def words(raw):
    """Python str.split() with no argument: every whitespace run separates words."""
    return WORD_RE.findall(raw)


def split_head(rest):
    """Split '<id> <text...>' keeping the text verbatim."""
    if not rest:
        return None
    return rest.split(None, 1)


def tokenize(text):
    """Return (token, line_no, prefix_len) triples in reading order."""
    out = []
    lines = text.split("\n")
    for idx, line in enumerate(lines):
        pos = 0
        ln = len(line)
        while pos < ln:
            if line[pos] in " \t\r":
                pos += 1
                continue
            start = pos
            while pos < ln and line[pos] not in " \t\r":
                pos += 1
            out.append((line[start:pos], idx + 1, start))
    return out


def parse_group(tok):
    m = GROUP_RE.fullmatch(tok)
    if m is None:
        return None
    lo = min(int(m.group(1)), ID_CEILING)
    hi = min(int(m.group(2)), ID_CEILING)
    if lo > hi:
        return None
    return (lo, hi)


def rule_long_line(lines):
    out = []
    for idx, line in enumerate(lines):
        if len(line) > LONG_LINE_LIMIT:
            out.append(Violation("R1", idx + 1, f"len={len(line)}", 2))
    return out


def rule_forbidden(tokens, lang):
    marks = FORBIDDEN.get(lang)
    if marks is None:
        return []
    out = []
    for tok, ln, _pos in tokens:
        if tok in marks:
            out.append(Violation("R2", ln, f"token={tok}", 3))
    return out


def rule_duplicate(tokens):
    counts = {}
    for tok, _ln, _pos in tokens:
        if parse_group(tok) is not None:
            continue
        if ALNUM_RE.match(tok) is None:
            continue
        counts[tok] = counts.get(tok, 0) + 1
    out = []
    for tok in sorted(counts):
        cnt = counts[tok]
        if cnt >= 3:
            out.append(Violation("R3", 0, f"token={tok} n={cnt}", 1))
    return out


def rule_deep_nest(tokens):
    out = []
    for tok, ln, _pos in tokens:
        depth = 0
        for ch in tok:
            if ch == "{":
                depth += 1
        if depth >= DEEP_NEST_LIMIT:
            out.append(Violation("R4", ln, f"depth={depth}", 2))
    return out


def rule_group_missing(tokens):
    groups = {}
    for tok, _ln, _pos in tokens:
        rng = parse_group(tok)
        if rng is None:
            continue
        groups.setdefault(rng, set()).add(tok)
    out = []
    for lo, hi in sorted(groups):
        present = set()
        for tok in groups[(lo, hi)]:
            m = GROUP_RE.fullmatch(tok)
            present.add(min(int(m.group(1)), ID_CEILING))
            present.add(min(int(m.group(2)), ID_CEILING))
        span = hi - lo + 1
        missing = 0
        first = -1
        if span <= GROUP_LIMIT:
            for ident in range(lo, hi + 1):
                if ident not in present:
                    missing += 1
                    if first < 0:
                        first = ident
        if missing > 0:
            detail = f"grp={lo}-{hi} missing={first} cnt={missing}"
            out.append(Violation("R5", 0, detail, 2 * missing))
    return out


def rule_naming(tokens):
    out = []
    for tok, ln, _pos in tokens:
        if len(tok) < 3:
            continue
        if NAME_RE.match(tok) is None:
            continue
        if LOWER_RE.search(tok) is not None:
            continue
        out.append(Violation("R6", ln, f"token={tok}", 1))
    return out


def run_rules(text, lang):
    lines = text.split("\n")
    tokens = tokenize(text)
    viols = []
    viols.extend(rule_long_line(lines))
    viols.extend(rule_forbidden(tokens, lang))
    viols.extend(rule_duplicate(tokens))
    viols.extend(rule_deep_nest(tokens))
    viols.extend(rule_group_missing(tokens))
    viols.extend(rule_naming(tokens))
    viols.sort(key=lambda v: (v.line, v.rule, v.detail))
    return Report(viols, len(lines))
