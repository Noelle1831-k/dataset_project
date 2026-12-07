"""Aggregate statistical rollups and canonical protocol line formatting."""


def total_area(frames):
    """Sum the body area of every frame in the iterable."""
    total = 0
    for frame in frames:
        total += frame.area()
    return total


def used_pixels(layout):
    """Painted pixels, clipped to the canvas so coverage stays bounded."""
    frames = list(layout.frames.values())
    return min(total_area(frames), layout.area())


def coverage_bps(used, canvas):
    """Floored basis-point coverage of a canvas."""
    if canvas <= 0:
        return 0
    return (used * 10000) // canvas


def mean_area(frames):
    """Floored mean frame area, zero for an empty composition."""
    count = len(frames)
    if count == 0:
        return 0
    return total_area(frames) // count


def median_area(frames):
    """Middle frame area, averaging the two middles for even counts."""
    if not frames:
        return 0
    areas = sorted(frame.area() for frame in frames)
    mid = len(areas) // 2
    if len(areas) % 2 == 1:
        return areas[mid]
    return (areas[mid - 1] + areas[mid]) // 2


def border_total(frames):
    """Total painted border ring area across all frames."""
    total = 0
    for frame in frames:
        total += frame.ring_px()
    return total


def outliers(frames, mean):
    """Count undersized and oversized frames against the floored mean."""
    small = 0
    large = 0
    if mean <= 0:
        return (small, large)
    for frame in frames:
        area = frame.area()
        if area * 2 < mean:
            small += 1
        if area > 2 * mean:
            large += 1
    return (small, large)


def format_frame(layout_id, frame):
    """Render one frame record with its area and floored centre."""
    cx, cy = frame.center()
    return (f"FRAME {layout_id} {frame.photo} x={frame.x} y={frame.y} w={frame.w} "
            f"h={frame.h} border={frame.border} z={frame.zorder} area={frame.area()} "
            f"center={cx},{cy}")


def format_fit(layout):
    """Render the coverage header line for a layout."""
    frames = list(layout.frames.values())
    used = used_pixels(layout)
    return (f"FIT {layout.ident} frames={len(frames)} "
            f"coverage_bps={coverage_bps(used, layout.area())} "
            f"used_px={used} free_px={layout.area() - used}")


def format_rank(index, frame):
    """Render one leaderboard row with a 1-based index."""
    return (f"RANK {index} {frame.photo} area={frame.area()} "
            f"border={frame.border} z={frame.zorder}")


def format_report(layout, bordered, hero):
    """Render the single-line aggregate report for a layout."""
    frames = list(layout.frames.values())
    used = used_pixels(layout)
    mean = mean_area(frames)
    median = median_area(frames)
    small, large = outliers(frames, mean)
    hero_id = hero.photo if hero is not None else "-"
    return (f"REPORT {layout.ident} canvas={layout.width}x{layout.height} "
            f"frames={len(frames)} used_px={used} "
            f"coverage_bps={coverage_bps(used, layout.area())} mean_area={mean} "
            f"median_area={median} border_px={border_total(frames)} "
            f"bordered={bordered} hero={hero_id} small={small} large={large}")
