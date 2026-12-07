from analytics import image_stats

METRICS = ("luma", "contrast", "color")


def metric_supported(name):
    return name in METRICS


def rank_value(image, metric):
    stats = image_stats(image)
    if metric == "luma":
        return stats["avgL"]
    if metric == "contrast":
        return stats["maxL"] - stats["minL"]
    return max(stats["avgR"], stats["avgG"], stats["avgB"]) - min(stats["avgR"], stats["avgG"], stats["avgB"])


def top_lines(images, k, metric):
    entries = []
    for image in images:
        entries.append((rank_value(image, metric), image.iid))
    entries.sort(key=lambda entry: (-entry[0], entry[1]))
    limit = min(k, len(entries))
    lines = ["TOP %d" % limit]
    for index in range(limit):
        value, iid = entries[index]
        lines.append("RANK %d %s %d" % (index + 1, iid, value))
    return lines
