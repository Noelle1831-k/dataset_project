"""Deterministic source renderer, score calculator and report formatters."""

from domain import classify


def _normalize(text):
    """Collapse gaps and separate configuration keywords from parentheses."""
    compact = "".join(text.split())
    for keyword in ("if", "for", "while", "switch", "return"):
        prefix = keyword + "("
        if compact.startswith(prefix):
            return keyword + " " + compact[len(keyword):]
    return compact


def format_source(code, indent_width):
    """Render one statement or brace per line; return lines, depth and score."""
    lines = []
    buffer = []
    depth = 0
    max_depth = 0

    def emit(text):
        lines.append((" " * (indent_width * depth)) + text)

    def flush(suffix=""):
        text = _normalize("".join(buffer))
        buffer.clear()
        if text:
            emit(text + suffix)
        elif suffix:
            emit(suffix)

    for character in code:
        if character == "{":
            text = _normalize("".join(buffer))
            buffer.clear()
            if text == "else" and lines and lines[-1].strip() == "}":
                lines[-1] += " else {"
            elif text:
                emit(text + " {")
            else:
                emit("{")
            depth += 1
            if depth > max_depth:
                max_depth = depth
        elif character == "}":
            flush()
            depth = max(0, depth - 1)
            emit("}")
        elif character == ";":
            flush(";")
        else:
            buffer.append(character)
    flush()

    line_count = len(lines)
    score = 100 - 3 * (line_count - 1) - 5 * max_depth - len(code) // 20
    score = max(0, min(100, score))
    return lines, max_depth, score


def summarize(documents):
    """Compute integer mean, lower median, maximum and clean-count."""
    if not documents:
        return {"count": 0, "mean": 0, "median": 0, "max": 0, "high": 0}
    scores = sorted(document.score for document in documents)
    count = len(scores)
    middle = count // 2
    if count % 2 == 1:
        median = scores[middle]
    else:
        median = (scores[middle - 1] + scores[middle]) // 2
    return {
        "count": count,
        "mean": sum(scores) // count,
        "median": median,
        "max": scores[-1],
        "high": sum(1 for score in scores if score >= 80),
    }


def render_format(document, rendered):
    """Format the FORMAT response and rendered source block."""
    header = ("OK FORMAT id=%s rev=%d score=%d grade=%s lines=%d depth=%d"
              % (document.ident, document.revision, document.score,
                 document.grade, document.lines, document.depth))
    output = [header, "BEGIN " + document.ident]
    for line in rendered:
        output.append("| " + line)
    output.append("END " + document.ident)
    return output


def render_leaderboard(documents, stats):
    """Format a ranked table with integer aggregate rollups."""
    header = ("OK LEADERBOARD matched=%d shown=%d mean=%d median=%d max=%d high=%d"
              % (stats["count"], len(documents), stats["mean"], stats["median"],
                 stats["max"], stats["high"]))
    output = [header]
    rank = 1
    for document in documents:
        output.append("# %d id=%s lang=%s score=%d grade=%s lines=%d depth=%d"
                      % (rank, document.ident, document.lang, document.score,
                         document.grade, document.lines, document.depth))
        rank += 1
    return output
