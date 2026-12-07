"""Create, update, delete and event state transitions with invariant checks."""

import history
import parser
import store


def do_add(state, tokens):
    """CAM_ADD id zone tier bitrate retention active"""
    if len(tokens) != 7:
        return ["ERR ARG_COUNT"]
    cid = tokens[1]
    zone = tokens[2]
    if not parser.is_valid_id(cid):
        return ["ERR BAD_ID"]
    if not parser.is_valid_id(zone):
        return ["ERR BAD_ID"]
    code, tier = parser.parse_bounded(tokens[3], 1, 5)
    if code is not None:
        return [code]
    code, bitrate = parser.parse_bounded(tokens[4], 0, 100000)
    if code is not None:
        return [code]
    code, retention = parser.parse_bounded(tokens[5], 0, 365)
    if code is not None:
        return [code]
    code, active = parser.parse_bounded(tokens[6], 0, 1)
    if code is not None:
        return [code]
    if state.find(cid) is not None:
        return ["ERR DUP_ID"]
    if state.count() >= store.MAX_CAMS:
        return ["ERR RANGE"]
    history.push(state)
    state.add(store.Camera(cid, zone, tier, bitrate, retention, active))
    return ["OK ADD " + cid]


def do_update(state, tokens):
    """CAM_UPDATE id tier bitrate retention active"""
    if len(tokens) != 6:
        return ["ERR ARG_COUNT"]
    cid = tokens[1]
    if not parser.is_valid_id(cid):
        return ["ERR BAD_ID"]
    code, tier = parser.parse_bounded(tokens[2], 1, 5)
    if code is not None:
        return [code]
    code, bitrate = parser.parse_bounded(tokens[3], 0, 100000)
    if code is not None:
        return [code]
    code, retention = parser.parse_bounded(tokens[4], 0, 365)
    if code is not None:
        return [code]
    code, active = parser.parse_bounded(tokens[5], 0, 1)
    if code is not None:
        return [code]
    cam = state.find(cid)
    if cam is None:
        return ["ERR NO_ID"]
    history.push(state)
    cam.tier = tier
    cam.bitrate = bitrate
    cam.retention = retention
    cam.active = active
    return ["OK UPDATE " + cid]


def do_del(state, tokens):
    """CAM_DEL id"""
    if len(tokens) != 2:
        return ["ERR ARG_COUNT"]
    cid = tokens[1]
    if not parser.is_valid_id(cid):
        return ["ERR BAD_ID"]
    if state.find(cid) is None:
        return ["ERR NO_ID"]
    history.push(state)
    state.drop(cid)
    return ["OK DEL " + cid]


def do_event(state, tokens):
    """EVENT id kind severity"""
    if len(tokens) != 4:
        return ["ERR ARG_COUNT"]
    cid = tokens[1]
    if not parser.is_valid_id(cid):
        return ["ERR BAD_ID"]
    kind = tokens[2]
    if not parser.is_valid_kind(kind):
        return ["ERR BAD_KIND"]
    code, severity = parser.parse_bounded(tokens[3], 1, 10)
    if code is not None:
        return [code]
    cam = state.find(cid)
    if cam is None:
        return ["ERR NO_ID"]
    if len(state.events) >= store.MAX_EVENTS:
        return ["ERR RANGE"]
    history.push(state)
    state.append_event(cam, severity)
    label = store.cam_state(cam)
    return ["OK EVENT " + cid + " " + label]
