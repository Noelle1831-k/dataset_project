"""Case-insensitive relevance search with optional category and rating filters."""

from parser import contains_text, in_range, lower_ascii, parse_int, valid_text


def relevance(item, needle):
    score = 0
    title = lower_ascii(item.title)
    if title == needle:
        score += 80
    if needle in title:
        score += 40
    if needle in lower_ascii(item.category):
        score += 15
    for note in item.notes:
        if needle in lower_ascii(note):
            score += 10
    return score


def search_pairs(store, keyword, category, minimum):
    needle = lower_ascii(keyword)
    pairs = []
    for item in store.all_items():
        if category is not None and lower_ascii(item.category) != lower_ascii(category):
            continue
        if minimum is not None and item.rating < minimum:
            continue
        score = relevance(item, needle)
        if score > 0:
            pairs.append((item, score))
    pairs.sort(key=lambda pair: (-pair[1], -pair[0].rating, -pair[0].year, pair[0].ident))
    return pairs


def run_search(store, args):
    if len(args) < 1 or len(args) > 3:
        return ["ERR ARG"]
    keyword = args[0]
    if not valid_text(keyword, 48):
        return ["ERR ARG"]
    category = None
    minimum = None
    if len(args) >= 2:
        category = args[1]
        if not valid_text(category, 24):
            return ["ERR ARG"]
    if len(args) == 3:
        minimum = parse_int(args[2])
        if minimum is None:
            return ["ERR ARG"]
        if not in_range(minimum, 0, 100):
            return ["ERR RANGE"]
    pairs = search_pairs(store, keyword, category, minimum)
    lines = ["RESULT " + str(len(pairs))]
    for item, score in pairs:
        lines.append(
            "HIT {} {} {} {} {} {} {} {} {}".format(
                item.ident, score, item.rating, item.year, item.bookmark,
                item.highlight, len(item.notes), item.title, item.category
            )
        )
    return lines
