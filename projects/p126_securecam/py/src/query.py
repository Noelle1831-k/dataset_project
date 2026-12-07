"""Filtering, range scans and record formatting for listing queries."""

import parser
import store


def cam_line(cam):
    """One canonical camera record line."""
    return "CAM %s %s %d %d %d %d %s %d %d" % (
        cam.cid, cam.zone, cam.tier, cam.bitrate, cam.retention,
        cam.active, store.cam_state(cam), cam.alerts, cam.warns)


def ordered_cams(state):
    """Every camera in ascending id order so listings are stable."""
    ids = []
    for key in state.cams:
        ids.append(key)
    ids.sort()
    out = []
    for key in ids:
        out.append(state.cams[key])
    return out


def do_query(state, tokens):
    if len(tokens) < 2:
        return ["ERR ARG_COUNT"]
    sub = tokens[1]
    if sub not in ("ID", "ZONE", "TIER", "STATE"):
        return ["ERR BAD_SUB"]
    if len(tokens) != 3:
        return ["ERR ARG_COUNT"]
    if sub == "ID":
        return query_id(state, tokens[2])
    if sub == "ZONE":
        return query_zone(state, tokens[2])
    if sub == "TIER":
        return query_tier(state, tokens[2])
    return query_state(state, tokens[2])


def query_id(state, text):
    if not parser.is_valid_id(text):
        return ["ERR BAD_ID"]
    cam = state.find(text)
    if cam is None:
        return ["ERR NO_ID"]
    return [cam_line(cam)]


def query_zone(state, text):
    if not parser.is_valid_id(text):
        return ["ERR BAD_ID"]
    lines = []
    for cam in ordered_cams(state):
        if cam.zone == text:
            lines.append(cam_line(cam))
    if not lines:
        return ["NONE"]
    return lines


def query_tier(state, text):
    code, tier = parser.parse_bounded(text, 1, 5)
    if code is not None:
        return [code]
    lines = []
    for cam in ordered_cams(state):
        if cam.tier == tier:
            lines.append(cam_line(cam))
    if not lines:
        return ["NONE"]
    return lines


def query_state(state, text):
    if text not in ("ALERT", "WARN", "OK"):
        return ["ERR BAD_SUB"]
    lines = []
    for cam in ordered_cams(state):
        if store.cam_state(cam) == text:
            lines.append(cam_line(cam))
    if not lines:
        return ["NONE"]
    return lines
