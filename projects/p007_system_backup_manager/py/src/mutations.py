"""State transitions: volume creation and snapshot capture."""
from store import Snapshot, Volume
import analytics
import parser


def capture(vol, kind, items, explicit):
    """Append one snapshot and return it."""
    ratio = analytics.applied_ratio(vol)
    logical = items
    stored = analytics.stored_bytes(logical, ratio)
    parent = len(vol.snaps) - 1
    sid = len(vol.snaps) + 1
    origin = "SNAP" if explicit else "BACKUP"
    snap = Snapshot(sid, kind, items, logical, stored, parent, origin)
    vol.snaps.append(snap)
    return snap


def create_volume(vault, history, tokens):
    if len(tokens) != 4:
        return [parser.ERR_ARGS]
    name = tokens[1]
    if not parser.valid_name(name):
        return [parser.ERR_RANGE]
    size = parser.valid_int(tokens[2])
    if not parser.in_size_range(size):
        return [parser.ERR_RANGE]
    comp = parser.valid_int(tokens[3])
    if comp is None or (comp != 0 and comp != 1):
        return [parser.ERR_RANGE]
    if vault.find_name(name) is not None:
        return [parser.ERR_DUP]
    vid = vault.alloc_vid()
    vol = Volume(vid, name, size, comp)
    vault.volumes[vid] = vol
    history.record(("CREATE", vid))
    gain = analytics.compression_gain(size, vol.ratio())
    return [
        "CREATE %s name=%s size=%d comp=%d gain=%d"
        % (vid, name, size, comp, gain)
    ]


def take_backup(vault, history, tokens):
    if len(tokens) != 3:
        return [parser.ERR_ARGS]
    vid = tokens[1]
    vol = vault.find(vid)
    if vol is None:
        return [parser.ERR_NOTFOUND]
    items = parser.valid_int(tokens[2])
    if items is None or items > parser.MAX_ITEMS:
        return [parser.ERR_RANGE]
    kind = "incr" if len(vol.snaps) > 0 else "full"
    snap = capture(vol, kind, items, False)
    history.record(("BACKUP", vid, snap.sid))
    return [
        "BACKUP %s S%d kind=%s stored=%d saving=%d"
        % (vid, snap.sid, kind, snap.stored, snap.savings)
    ]


def explicit_snap(vault, history, tokens):
    if len(tokens) != 4:
        return [parser.ERR_ARGS]
    vid = tokens[1]
    vol = vault.find(vid)
    if vol is None:
        return [parser.ERR_NOTFOUND]
    kind = tokens[2].lower()
    if kind != "full" and kind != "incr":
        return [parser.ERR_KIND]
    items = parser.valid_int(tokens[3])
    if items is None or items > parser.MAX_ITEMS:
        return [parser.ERR_RANGE]
    if kind == "incr" and not vol.has_full():
        return [parser.ERR_STATE]
    snap = capture(vol, kind, items, True)
    history.record(("SNAP", vid, snap.sid, kind, items))
    return [
        "SNAP %s S%d kind=%s stored=%d saving=%d"
        % (vid, snap.sid, kind, snap.stored, snap.savings)
    ]
