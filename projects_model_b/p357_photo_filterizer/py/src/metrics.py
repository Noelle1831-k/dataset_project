"""Statistical rollups and canonical output formatters."""


def mean_bp(values):
    """Mean of integer values expressed in basis points, floor division."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total * 100 // len(values)


def percentile(values, rank):
    """Nearest-rank-free percentile using the lower integer index."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (len(ordered) - 1) * rank // 100
    return ordered[index]


def median(values):
    """Lower median for an even-sized integer collection."""
    return percentile(values, 50)


def format_photo(photo):
    """Render one photo as a stable key=value record."""
    return "PHOTO id=%s filter=%s intensity=%d pixels=%d score=%d revisions=%d" % (
        photo.photo_id,
        photo.filter_name,
        photo.intensity,
        photo.pixels,
        photo.score(),
        photo.revisions,
    )


def format_results(photos):
    """Render a count header followed by deterministic photo records."""
    lines = ["RESULT count=%d" % len(photos)]
    for photo in photos:
        lines.append(format_photo(photo))
    return lines


def format_ranking(photos):
    """Render a rank header and one line per top-K position."""
    lines = ["RANKED count=%d" % len(photos)]
    for index, photo in enumerate(photos, 1):
        lines.append(
            "RANK rank=%d id=%s score=%d revisions=%d"
            % (index, photo.photo_id, photo.score(), photo.revisions)
        )
    return lines


def top_filter(counts):
    """Choose the most used filter with lexical tie-breaking."""
    best_name = "none"
    best_count = -1
    for name in sorted(counts):
        count = counts[name]
        if count > best_count:
            best_name = name
            best_count = count
    return best_name


def render_report(registry, journal):
    """Build the aggregate report using only integer arithmetic."""
    photos = registry.all()
    intensities = [photo.intensity for photo in photos]
    counts = registry.filter_counts()
    return (
        "REPORT photos=%d edited=%d rollbacks=%d mean_intensity_bp=%d "
        "median_intensity=%d p90_intensity=%d total_pixels=%d top_filter=%s history=%d"
        % (
            len(photos),
            registry.edit_count,
            registry.rollback_count,
            mean_bp(intensities),
            median(intensities),
            percentile(intensities, 90),
            registry.total_pixels(),
            top_filter(counts),
            journal.total_depth(),
        )
    )
