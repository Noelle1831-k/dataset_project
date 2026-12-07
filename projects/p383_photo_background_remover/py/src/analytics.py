"""Aggregate workspace statistics and integer report formatting."""

from parser import need_argc


def global_mean(store):
    """Floor mean tone across every pixel of every canvas."""
    total = 0
    count = 0
    for image_id in store.order:
        image = store.images[image_id]
        for tone in image.pixels:
            total += tone
            count += 1
    if count == 0:
        return 0
    return total // count


def totals(store):
    """Accumulate pixel, subject and background counts workspace wide."""
    pixels = 0
    subject = 0
    for image_id in store.order:
        image = store.images[image_id]
        pixels += len(image.pixels)
        subject += image.subject_count()
    background = pixels - subject
    return pixels, subject, background


def cmd_stats(store, history, args):
    """Render a one-line workspace aggregate report."""
    need_argc(args, 0)
    pixels, subject, background = totals(store)
    mean = global_mean(store)
    parts = [
        "STATS",
        "images=" + str(store.count()),
        "pixels=" + str(pixels),
        "subject=" + str(subject),
        "background=" + str(background),
        "mean=" + str(mean),
    ]
    return [" ".join(parts)]
