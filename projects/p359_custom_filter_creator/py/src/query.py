"""Read-only queries: image metrics, histograms and filter previews."""

import analytics
import mutations
import parser
import store


def query_image(state, tokens):
    if len(tokens) != 2:
        return "ERR SYNTAX"
    image_id = tokens[1]
    if not parser.valid_id(image_id):
        return "ERR ARG"
    image = store.find_image(state, image_id)
    if image is None:
        return "ERR NOTFOUND"
    metrics = analytics.grid_metrics(image["grid"])
    return "OK QUERY %s %d %d %d %d %d %d %d" % (
        image_id, image["w"], image["h"], metrics["checksum"],
        metrics["mean"], metrics["min"], metrics["max"], metrics["median"])


def histogram(state, tokens):
    if len(tokens) != 3:
        return "ERR SYNTAX"
    image_id = tokens[1]
    if not parser.valid_id(image_id):
        return "ERR ARG"
    bins = parser.parse_int(tokens[2])
    if bins is None:
        return "ERR ARG"
    if not parser.in_range(bins, 1, 16):
        return "ERR DOMAIN"
    image = store.find_image(state, image_id)
    if image is None:
        return "ERR NOTFOUND"
    counts = [0] * bins
    for value in image["grid"]:
        slot = (value * bins) // 256
        counts[slot] += 1
    lines = ["HIST %s %d" % (image_id, bins)]
    index = 0
    while index < bins:
        lines.append("%d %d" % (index, counts[index]))
        index += 1
    return "\n".join(lines)


def preview(state, tokens):
    if len(tokens) != 3:
        return "ERR SYNTAX"
    image_id = tokens[1]
    filter_id = tokens[2]
    if not parser.valid_id(image_id) or not parser.valid_id(filter_id):
        return "ERR ARG"
    image = store.find_image(state, image_id)
    if image is None:
        return "ERR NOTFOUND"
    preset = store.find_filter(state, filter_id)
    if preset is None:
        return "ERR NOTFOUND"
    grid = mutations.transform_grid(image["grid"], image["w"], image["h"], preset)
    metrics = analytics.grid_metrics(grid)
    return "OK PREVIEW %s %s %d %d %d %d" % (
        image_id, filter_id, metrics["checksum"], metrics["mean"],
        metrics["min"], metrics["max"])
