"""Integer statistical rollups and canonical output formatters."""


def mean_length(recipes):
    """Floor-average recipe length, or zero for an empty collection."""
    if not recipes:
        return 0
    total = 0
    for recipe in recipes:
        total += recipe.length
    return total // len(recipes)


def median_length(recipes):
    """Lower-middle median with an exact integer average for even counts."""
    lengths = sorted(recipe.length for recipe in recipes)
    if not lengths:
        return 0
    middle = len(lengths) // 2
    if len(lengths) % 2 == 1:
        return lengths[middle]
    return (lengths[middle - 1] + lengths[middle]) // 2


def max_score(recipes):
    """Maximum stored strength score, or zero when empty."""
    best = 0
    for recipe in recipes:
        if recipe.score > best:
            best = recipe.score
    return best


def outlier_count(recipes):
    """Count recipes whose score is zero after generation."""
    total = 0
    for recipe in recipes:
        if recipe.generated and recipe.score == 0:
            total += 1
    return total


def render_filter(recipes):
    """Render FILTER header, aggregate stats and REC rows."""
    lines = ["FILTER count=%d avg_len=%d median_len=%d max_score=%d" %
             (len(recipes), mean_length(recipes), median_length(recipes),
              max_score(recipes))]
    for recipe in recipes:
        lines.append("REC id=%s len=%d classes=%d generated=%d score=%d" %
                     (recipe.rid, recipe.length,
                      recipe.upper + recipe.lower + recipe.digits + recipe.symbols,
                      int(recipe.generated), recipe.score))
    return lines


def render_rank(ordered, total):
    """Render RANK total and TOP rows for the limited ordering."""
    lines = ["RANK count=%d total=%d" % (len(ordered), total)]
    position = 1
    for recipe in ordered:
        lines.append("TOP rank=%d id=%s score=%d len=%d" %
                     (position, recipe.rid, recipe.score, recipe.length))
        position += 1
    return lines
