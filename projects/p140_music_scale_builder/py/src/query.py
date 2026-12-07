"""Read-only projections: scale rendering and filtered listings."""

from parser import failure


def show_scale(state, req):
    if not req.arity(2):
        return failure(req)
    sid = req.ident(1)
    if req.error:
        return failure(req)
    scale = state.find(sid)
    if scale is None:
        return "ERR NOENT"
    lines = ["SCALE %s %d %d %d %d" % (scale.id, scale.root, scale.lo, scale.hi, scale.count())]
    prev = 0
    for index in range(scale.count()):
        semitone = scale.degrees[index]
        lines.append("DEG %d %d %d" % (index + 1, semitone, semitone - prev))
        prev = semitone
    position = 0
    for octave in range(scale.lo, scale.hi + 1):
        for semitone in scale.degrees:
            position += 1
            midi = 12 * (octave + 1) + scale.root + semitone
            lines.append("PITCH %d %d" % (position, midi))
    span = scale.span()
    lines.append("SPAN %d" % span)
    lines.append("CENTS %d" % (span * 100))
    return "\n".join(lines)


def list_scales(state, req):
    if not req.arity(2):
        return failure(req)
    token = req.tokens[1]
    filter_root = None
    if token != "*":
        filter_root = req.ranged(1, 0, 11)
        if req.error:
            return failure(req)
    rows = sorted(state.scales, key=lambda item: item.id)
    lines = []
    matched = 0
    for scale in rows:
        if filter_root is not None and scale.root != filter_root:
            continue
        matched += 1
        lines.append("SCALE %s %d %d %d %d" % (scale.id, scale.root, scale.lo, scale.hi, scale.count()))
    lines.append("COUNT %d" % matched)
    return "\n".join(lines)
