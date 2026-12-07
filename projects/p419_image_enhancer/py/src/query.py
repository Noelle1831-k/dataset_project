from analytics import histogram, image_stats
from parser import MAX_IMAGES, parse_int, valid_id
from ranking import metric_supported, top_lines


def stat_line(image):
    stats = image_stats(image)
    return ("STAT %s pixels=%d avgR=%d avgG=%d avgB=%d avgL=%d "
            "medL=%d minL=%d maxL=%d check=%d" % (
                image.iid, stats["n"], stats["avgR"], stats["avgG"],
                stats["avgB"], stats["avgL"], stats["medL"], stats["minL"],
                stats["maxL"], stats["check"]))


def hist_line(image):
    bins = histogram(image)
    parts = ["HIST " + image.iid]
    for index in range(8):
        parts.append("b%d=%d" % (index, bins[index]))
    return " ".join(parts)


def list_lines(store):
    lines = ["LIST %d" % store.count()]
    for image in store.all_images():
        lines.append("IMG %s %d %d %d" % (image.iid, image.w, image.h, image.w * image.h))
    return lines


def execute(store, tokens):
    if len(tokens) < 3:
        return "ERR BAD_ARGS"
    target = tokens[1]
    if target == "ALL":
        if len(tokens) == 3 and tokens[2] == "LIST":
            return "\n".join(list_lines(store))
        if len(tokens) == 5 and tokens[2] == "TOP":
            k = parse_int(tokens[3])
            metric = tokens[4]
            if k is None:
                return "ERR BAD_ARGS"
            if not metric_supported(metric):
                return "ERR METRIC"
            if k < 1 or k > MAX_IMAGES:
                return "ERR RANGE"
            return "\n".join(top_lines(store.all_images(), k, metric))
        return "ERR BAD_ARGS"
    if not valid_id(target):
        return "ERR BAD_ID"
    if len(tokens) != 3:
        return "ERR BAD_ARGS"
    image = store.get(target)
    if image is None:
        return "ERR NO_IMAGE"
    if tokens[2] == "STAT":
        return stat_line(image)
    if tokens[2] == "HIST":
        return hist_line(image)
    return "ERR BAD_ARGS"
