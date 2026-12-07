from parser import CATEGORIES


def stats(store, hist, tokens):
    if len(tokens) != 1:
        return ["ERR ARGS"]
    live = [exp for exp in store.exps if exp.active]
    n = len(live)
    seats = 0
    booked = 0
    total_cost = 0
    rating_sum = 0
    for exp in live:
        seats += exp.seats
        booked += exp.booked
        total_cost += exp.cost
        rating_sum += exp.rating
    costs = sorted(exp.cost for exp in live)
    median = costs[(n - 1) // 2] if n > 0 else 0
    mean_cost = total_cost // n if n > 0 else 0
    avg_rating = rating_sum // n if n > 0 else 0
    util_bp = booked * 10000 // seats if seats > 0 else 0
    revenue = 0
    cat_rev = {cat: 0 for cat in CATEGORIES}
    for book in store.books:
        if not book.active:
            continue
        revenue += book.cost
        exp = store.find(book.eid)
        if exp is not None:
            cat_rev[exp.cat] += book.cost
    top = "none"
    best = 0
    for cat in sorted(CATEGORIES):
        if cat_rev[cat] > best:
            best = cat_rev[cat]
            top = cat
    line = ("STATS n=%d seats=%d booked=%d revenue=%d mean_cost=%d "
            "median_cost=%d util_bp=%d avg_rating=%d top=%s" % (
                n, seats, booked, revenue, mean_cost,
                median, util_bp, avg_rating, top))
    return [line]
