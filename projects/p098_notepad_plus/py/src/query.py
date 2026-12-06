def count_occurrences(text, needle):
    if not needle:
        return 0
    total = 0
    start = 0
    while True:
        hit = text.find(needle, start)
        if hit < 0:
            break
        total += 1
        start = hit + len(needle)
    return total


def replace_all(text, needle, replacement):
    if not needle:
        return text, 0
    pieces = []
    start = 0
    total = 0
    while True:
        hit = text.find(needle, start)
        if hit < 0:
            pieces.append(text[start:])
            break
        pieces.append(text[start:hit])
        pieces.append(replacement)
        total += 1
        start = hit + len(needle)
    return "".join(pieces), total


def search_doc(doc, needle):
    total = 0
    first_line = -1
    first_col = -1
    for index, text in enumerate(doc.lines):
        hits = count_occurrences(text, needle)
        total += hits
        if hits > 0 and first_line < 0:
            first_line = index + 1
            first_col = text.find(needle) + 1
    return total, first_line, first_col
