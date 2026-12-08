"""Stateful frame and panorama operations with policy enforcement."""

from domain import (EXPOSURE_MAX, EXPOSURE_MIN, MAX_PLAN_FRAMES, MODE_BAND,
                    MODE_FACTOR, MODES, OVERLAP_MAX, OVERLAP_MIN, ROTATION_MAX,
                    ROTATION_MIN, TINT_MAX, TINT_MIN, WIDTH_MAX, WIDTH_MIN,
                    Frame, Project, clamp, grade_for, in_range)
from lexer import split_list, take_int, valid_tag

FRAME_FIELDS = (
    ("width", WIDTH_MIN, WIDTH_MAX, True, 0),
    ("height", WIDTH_MIN, WIDTH_MAX, True, 0),
    ("exposure", EXPOSURE_MIN, EXPOSURE_MAX, False, 5000),
    ("rotation", ROTATION_MIN, ROTATION_MAX, False, 0),
    ("overlap", OVERLAP_MIN, OVERLAP_MAX, False, 20),
    ("tint", TINT_MIN, TINT_MAX, False, 0),
)


def _register(args, registry):
    allowed = {spec[0] for spec in FRAME_FIELDS}
    if any(key not in allowed and key != "id" for key in args):
        return "ARG", ""
    fid = args.get("id", "")
    if not valid_tag(fid):
        return "ARG", ""
    values = {}
    for name, low, high, required, default in FRAME_FIELDS:
        if name not in args:
            if required:
                return "ARG", ""
            values[name] = default
            continue
        error, value = take_int(args, name, False, default)
        if error:
            return error, ""
        if not in_range(value, low, high):
            return "RANGE", ""
        values[name] = value
    frame = Frame(fid, values["width"], values["height"], values["exposure"],
                  values["rotation"], values["overlap"], values["tint"])
    error = registry.add_frame(frame)
    if error:
        return error, ""
    return None, "OK REGISTER id=%s frames=%d" % (fid, registry.frame_count())


def _remove(args, registry):
    if any(key != "id" for key in args):
        return "ARG", ""
    fid = args.get("id", "")
    if not valid_tag(fid):
        return "ARG", ""
    error = registry.remove_frame(fid)
    if error:
        return error, ""
    return None, "OK REMOVE id=%s remaining=%d" % (fid, registry.frame_count())


def _update(args, registry):
    editable = (("exposure", EXPOSURE_MIN, EXPOSURE_MAX),
                ("rotation", ROTATION_MIN, ROTATION_MAX),
                ("tint", TINT_MIN, TINT_MAX))
    if any(key not in ("id", "exposure", "rotation", "tint") for key in args):
        return "ARG", ""
    fid = args.get("id", "")
    if not valid_tag(fid):
        return "ARG", ""
    frame = registry.get_frame(fid)
    if frame is None:
        return "NOT_FOUND", ""
    changed = 0
    for name, low, high in editable:
        if name not in args:
            continue
        error, value = take_int(args, name, False, 0)
        if error:
            return error, ""
        if not in_range(value, low, high):
            return "RANGE", ""
        setattr(frame, name, value)
        changed += 1
    if changed == 0:
        return "ARG", ""
    return None, "OK UPDATE id=%s exposure=%d rotation=%d tint=%d" % (
        fid, frame.exposure, frame.rotation, frame.tint)


def _stitch(args, registry):
    if any(key not in ("project", "frames", "mode") for key in args):
        return "ARG", ""
    pid = args.get("project", "")
    if not valid_tag(pid):
        return "ARG", ""
    ids = split_list(args.get("frames", ""))
    if len(ids) < 2 or len(ids) > MAX_PLAN_FRAMES:
        return "ARG", ""
    if len(set(ids)) != len(ids):
        return "DUPLICATE", ""
    mode = args.get("mode", "linear").lower()
    if mode not in MODES:
        return "ARG", ""
    picked = []
    for fid in ids:
        if not valid_tag(fid):
            return "ARG", ""
        frame = registry.get_frame(fid)
        if frame is None:
            return "NOT_FOUND", ""
        picked.append(frame)
    width = picked[0].width
    min_overlap = 100
    for frame in picked[1:]:
        span = (frame.width * (100 - frame.overlap)) // 100
        if span < 1:
            span = 1
        width += span
        if frame.overlap < min_overlap:
            min_overlap = frame.overlap
    tallest = 0
    for frame in picked:
        if frame.height > tallest:
            tallest = frame.height
    height = (tallest * MODE_FACTOR[mode]) // 100
    if height < 1:
        height = 1
    pixels = width * height
    total = 0
    for frame in picked:
        total += frame.exposure
    mean_e = total // len(picked)
    spread = 0
    twist = 0
    for frame in picked:
        spread += abs(frame.exposure - mean_e)
        twist += abs(frame.rotation)
    spread = spread // len(picked)
    twist = twist // len(picked)
    penalty = spread * 2 + twist * 3 + (100 - min_overlap) * 5
    quality = clamp(10000 - penalty, 0, 10000)
    project = Project(pid, MODE_BAND[mode], mode, width, height, pixels, quality,
                      grade_for(quality), ids)
    error = registry.add_project(project)
    if error:
        return error, ""
    return None, ("OK STITCH project=%s band=%s width=%d height=%d pixels=%d "
                  "quality=%d grade=%s frames=%d") % (pid, project.band, width,
                  height, pixels, quality, project.grade, len(picked))


def dispatch(command, args, registry):
    """Route a mutating command to its handler."""
    table = {"REGISTER": _register, "UPDATE": _update, "REMOVE": _remove,
             "STITCH": _stitch}
    handler = table.get(command)
    if handler is None:
        return "UNKNOWN", ""
    return handler(args, registry)
