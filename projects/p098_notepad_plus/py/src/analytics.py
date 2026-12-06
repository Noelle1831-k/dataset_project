from ranking import score_doc


def doc_stats(doc):
    lines = len(doc.lines)
    chars = 0
    words = 0
    longest = 0
    indent = 0
    empty = 0
    for text in doc.lines:
        size = len(text)
        chars += size
        words += len(text.split())
        if size > longest:
            longest = size
        if size == 0:
            empty += 1
        elif text[0] in " \t":
            indent += 1
    return {
        "lines": lines,
        "chars": chars,
        "words": words,
        "longest": longest,
        "indent": indent,
        "empty": empty,
        "score": score_doc(doc),
    }


def format_stats(doc):
    stats = doc_stats(doc)
    return (
        "STATS %d lines=%d chars=%d words=%d longest=%d indent=%d empty=%d score=%d"
        % (
            doc.doc_id,
            stats["lines"],
            stats["chars"],
            stats["words"],
            stats["longest"],
            stats["indent"],
            stats["empty"],
            stats["score"],
        )
    )
