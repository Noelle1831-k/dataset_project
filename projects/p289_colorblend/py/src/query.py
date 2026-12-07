def div_trunc(numerator, denominator):
    if numerator >= 0:
        return numerator // denominator
    return -((-numerator) // denominator)


def mix_channel(low, high, rise, run):
    value = low + div_trunc((high - low) * rise, run)
    if value < 0:
        return 0
    if value > 255:
        return 255
    return value


def channels(stop):
    return (stop.r, stop.g, stop.b, stop.a)


def blend_color(store, pos):
    ordered = store.ordered()
    if len(ordered) == 0:
        return None
    first = ordered[0]
    if pos <= first.pos:
        return channels(first)
    highest_pos = ordered[-1].pos
    highest = ordered[0]
    for item in ordered:
        if item.pos == highest_pos:
            highest = item
            break
    if pos >= highest_pos:
        return channels(highest)
    lower = None
    upper = None
    for item in ordered:
        if item.pos == pos:
            return channels(item)
        if item.pos < pos:
            if lower is None or item.pos > lower.pos:
                lower = item
        elif upper is None:
            upper = item
    run = upper.pos - lower.pos
    rise = pos - lower.pos
    red = mix_channel(lower.r, upper.r, rise, run)
    green = mix_channel(lower.g, upper.g, rise, run)
    blue = mix_channel(lower.b, upper.b, rise, run)
    alpha = mix_channel(lower.a, upper.a, rise, run)
    return (red, green, blue, alpha)


def format_listing(store):
    ordered = store.ordered()
    lines = ["OK LIST %d" % len(ordered)]
    for item in ordered:
        lines.append("ITEM %s %d %d %d %d %d" % (
            item.sid, item.pos, item.r, item.g, item.b, item.a))
    return lines
