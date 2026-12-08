"""Integer statistical rollups and canonical output helpers."""

from domain import vibrancy


def render_ids(identifiers):
    """Render a comma-separated id list using '-' as the empty sentinel."""
    if not identifiers:
        return "-"
    return ",".join(identifiers)


def percentile_nearest_rank(values, percent):
    """Index of the nearest-rank percentile for a non-empty sorted list."""
    size = len(values)
    rank = (percent * size + 99) // 100
    return rank - 1


def rollup(colors):
    """Compute floor means, lower median, p90 vibrancy, and hue span."""
    count = len(colors)
    if count == 0:
        return {
            "count": 0, "mean_sat": 0, "median_light": 0,
            "p90_vibrancy": 0, "mean_contrast": 0, "hue_span": 0,
        }
    sat_total = 0
    contrast_total = 0
    lights = []
    vibrancies = []
    hues = []
    for color in colors:
        sat_total += color.sat
        contrast_total += color.contrast
        lights.append(color.light)
        vibrancies.append(vibrancy(color))
        hues.append(color.hue)
    lights.sort()
    vibrancies.sort()
    middle = count // 2
    if count % 2 == 1:
        median_light = lights[middle]
    else:
        median_light = (lights[middle - 1] + lights[middle]) // 2
    p90_index = percentile_nearest_rank(vibrancies, 90)
    return {
        "count": count,
        "mean_sat": sat_total // count,
        "median_light": median_light,
        "p90_vibrancy": vibrancies[p90_index],
        "mean_contrast": contrast_total // count,
        "hue_span": max(hues) - min(hues),
    }


def render_report(colors):
    """Turn a metric dictionary into the single REPORT output line."""
    data = rollup(colors)
    return (
        f"REPORT count={data['count']} mean_sat={data['mean_sat']} "
        f"median_light={data['median_light']} p90_vibrancy={data['p90_vibrancy']} "
        f"mean_contrast={data['mean_contrast']} hue_span={data['hue_span']}"
    )
