"""Integer aggregate statistics over all sources or one category."""

from parser import lower_ascii, valid_text


def gather(store, category=None):
    chosen = []
    for item in store.all_items():
        if category is None or lower_ascii(item.category) == lower_ascii(category):
            chosen.append(item)
    return chosen


def summarize(store, category=None):
    chosen = gather(store, category)
    count = len(chosen)
    if count == 0:
        return "STATS 0 0 0 0 0 0 0 0"
    total = 0
    bookmarks = 0
    highlights = 0
    notes = 0
    minimum_year = chosen[0].year
    maximum_year = chosen[0].year
    ratings = []
    for item in chosen:
        total += item.rating
        ratings.append(item.rating)
        if item.bookmark:
            bookmarks += 1
        if item.highlight:
            highlights += 1
        notes += len(item.notes)
        if item.year < minimum_year:
            minimum_year = item.year
        if item.year > maximum_year:
            maximum_year = item.year
    ratings.sort()
    middle = count // 2
    if count % 2 == 1:
        median = ratings[middle]
    else:
        median = (ratings[middle - 1] + ratings[middle]) // 2
    average = total // count
    return "STATS {} {} {} {} {} {} {} {}".format(
        count, average, median, bookmarks, highlights, notes,
        minimum_year, maximum_year
    )


def run_stats(store, args):
    if len(args) > 1:
        return ["ERR ARG"]
    category = None
    if len(args) == 1:
        category = args[0]
        if not valid_text(category, 24):
            return ["ERR ARG"]
    return [summarize(store, category)]
