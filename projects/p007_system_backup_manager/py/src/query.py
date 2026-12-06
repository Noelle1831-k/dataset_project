"""Read-only commands: snapshot listing and restore simulation."""
import analytics
import parser
import ranking


def list_snapshots(vault, tokens):
    if len(tokens) != 3:
        return [parser.ERR_ARGS]
    vid = tokens[1]
    vol = vault.find(vid)
    if vol is None:
        return [parser.ERR_NOTFOUND]
    limit = parser.valid_int(tokens[2])
    cap = parser.clamp_limit(limit)
    if cap is None:
        return [parser.ERR_RANGE]
    logical, stored = vol.totals()
    lines = ["LIST %s n=%d total=%d stored=%d" % (vid, len(vol.snaps), logical, stored)]
    shown = ranking.select_recent(vol, cap)
    for snap in shown:
        lines.append(
            "  S%d kind=%s label=%s stored=%d saving=%d"
            % (snap.sid, snap.kind, snap.label(), snap.stored, snap.savings)
        )
    if len(shown) < len(vol.snaps):
        lines.append("  ... %d more" % (len(vol.snaps) - len(shown)))
    return lines


def restore_simulation(vault, tokens):
    if len(tokens) != 3:
        return [parser.ERR_ARGS]
    vid = tokens[1]
    vol = vault.find(vid)
    if vol is None:
        return [parser.ERR_NOTFOUND]
    sid = parser.valid_int(tokens[2])
    if sid is None or sid < 1 or sid > len(vol.snaps):
        return [parser.ERR_SNAP]
    snap = vol.snaps[sid - 1]
    cost = analytics.restore_cost(vol.snaps, sid)
    ck = analytics.checksum(cost, snap.logical)
    ok = 0
    if snap.stored > 0 or snap.kind == "full":
        ok = 1
    return [
        "RESTORE %s S%d cost=%d kind=%s ok=%d ck=%d"
        % (vid, sid, cost, snap.kind, ok, ck)
    ]
