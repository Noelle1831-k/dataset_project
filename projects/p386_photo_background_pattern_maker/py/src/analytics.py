"""Aggregate statistics, weighted scores and the REPORT digest."""
import parser
import query


def net_area(app, layer):
    """Pattern area minus the union of occluding elements, clamped at zero."""
    pattern = query.pattern_area(layer, app.w, app.h)
    blocked = query.union_area(query.elems_for_layer(app, layer.id))
    value = pattern - blocked
    if value < 0:
        return 0
    return value


def layer_score(app, layer):
    """Opacity weighted integer score in the 0..area domain."""
    return (net_area(app, layer) * layer.opacity) // 10000


def total_net(app):
    total = 0
    for layer in app.layers:
        total += net_area(app, layer)
    return total


def median_score(app):
    """Lower-median for odd counts and floored midpoint for even counts."""
    scores = []
    for layer in app.layers:
        scores.append(layer_score(app, layer))
    if not scores:
        return 0
    scores.sort()
    n = len(scores)
    mid = n // 2
    if n % 2 == 1:
        return scores[mid]
    return (scores[mid - 1] + scores[mid]) // 2


def feed(h, value):
    return (h * 131 + value) % parser.MOD


def digest(app):
    """Canonical rolling hash over canvas and every entity in order."""
    h = 7
    h = feed(h, app.w)
    h = feed(h, app.h)
    for layer in app.layers:
        h = feed(h, layer.id)
        h = feed(h, layer.style)
        h = feed(h, layer.color)
        h = feed(h, layer.size)
        h = feed(h, layer.opacity)
        h = feed(h, layer.repeat)
    for elem in app.elems:
        h = feed(h, elem.id)
        h = feed(h, elem.layer)
        h = feed(h, elem.x)
        h = feed(h, elem.y)
        h = feed(h, elem.w)
        h = feed(h, elem.h)
    return h


def handle_report(app, toks):
    if len(toks) != 1:
        return ["ERR SYNTAX"]
    if not app.active:
        return ["ERR STATE"]
    return [report_line(app)]


def report_line(app):
    count = len(app.layers)
    area = total_net(app)
    mean = 0
    if count > 0:
        mean = area // count
    line = "REPORT w={} h={} layers={} elems={} area={} mean={} median={} maxw={} styles={} digest={}".format(
        app.w, app.h, count, len(app.elems), area, mean, median_score(app),
        query.max_elem_width(app), query.style_count(app), digest(app))
    return line
