"""Command dispatcher: parses lines and mutates the vault."""
from models import Vault, Volume, Snapshot
import algo

ERR_ARGS = "ERR ARGS"
ERR_RANGE = "ERR RANGE"
ERR_DUP = "ERR DUP"
ERR_NOTFOUND = "ERR NOTFOUND"
ERR_KIND = "ERR KIND"
ERR_STATE = "ERR STATE"
ERR_SNAP = "ERR SNAP"
ERR_CMD = "ERR CMD"


class Engine:
    def __init__(self):
        self.vault = Vault()

    def handle(self, line):
        tokens = line.split()
        if not tokens:
            return None
        cmd = tokens[0].upper()
        out = []
        if cmd == "CREATE":
            self.do_create(tokens, out)
        elif cmd == "BACKUP":
            self.do_backup(tokens, out)
        elif cmd == "SNAP":
            self.do_snap(tokens, out)
        elif cmd == "RESTORE":
            self.do_restore(tokens, out)
        elif cmd == "UNDO":
            self.do_undo(tokens, out)
        elif cmd == "LIST":
            self.do_list(tokens, out)
        elif cmd == "STATS":
            self.do_stats(tokens, out)
        else:
            return ERR_CMD
        if not out:
            return ERR_ARGS
        return "\n".join(out)

    def capture(self, vol, kind, items, explicit):
        ratio = vol.ratio()
        logical = items
        stored = algo.stored_bytes(logical, ratio)
        parent = len(vol.snaps) - 1
        sid = len(vol.snaps) + 1
        origin = "SNAP" if explicit else "BACKUP"
        snap = Snapshot(sid, kind, items, logical, stored, parent, origin)
        vol.snaps.append(snap)
        return snap

    def do_create(self, tokens, out):
        if len(tokens) != 4:
            out.append(ERR_ARGS)
            return
        name = tokens[1]
        if len(name) > 24:
            out.append(ERR_RANGE)
            return
        size = algo.valid_int(tokens[2])
        if size is None or size < algo.MIN_SIZE or size > algo.MAX_SIZE:
            out.append(ERR_RANGE)
            return
        comp = algo.valid_int(tokens[3])
        if comp is None or comp != 0 and comp != 1:
            out.append(ERR_RANGE)
            return
        if self.vault.find_name(name) is not None:
            out.append(ERR_DUP)
            return
        vid = self.vault.alloc_vid()
        vol = Volume(vid, name, size, comp)
        self.vault.volumes[vid] = vol
        self.vault.push_history(("CREATE", vid))
        gain = algo.compression_gain(size, vol.ratio())
        out.append("CREATE %s name=%s size=%d comp=%d gain=%d" % (vid, name, size, comp, gain))

    def do_backup(self, tokens, out):
        if len(tokens) != 3:
            out.append(ERR_ARGS)
            return
        vid = tokens[1]
        vol = self.vault.find(vid)
        if vol is None:
            out.append(ERR_NOTFOUND)
            return
        items = algo.valid_int(tokens[2])
        if items is None or items > algo.MAX_ITEMS:
            out.append(ERR_RANGE)
            return
        kind = "incr" if len(vol.snaps) > 0 else "full"
        snap = self.capture(vol, kind, items, False)
        self.vault.push_history(("BACKUP", vid, snap.sid))
        out.append("BACKUP %s S%d kind=%s stored=%d saving=%d" % (vid, snap.sid, kind, snap.stored, snap.savings))

    def do_snap(self, tokens, out):
        if len(tokens) != 4:
            out.append(ERR_ARGS)
            return
        vid = tokens[1]
        vol = self.vault.find(vid)
        if vol is None:
            out.append(ERR_NOTFOUND)
            return
        kind = tokens[2].lower()
        if kind != "full" and kind != "incr":
            out.append(ERR_KIND)
            return
        items = algo.valid_int(tokens[3])
        if items is None or items > algo.MAX_ITEMS:
            out.append(ERR_RANGE)
            return
        if kind == "incr" and not vol.has_full():
            out.append(ERR_STATE)
            return
        snap = self.capture(vol, kind, items, True)
        self.vault.push_history(("SNAP", vid, snap.sid, kind, items))
        out.append("SNAP %s S%d kind=%s stored=%d saving=%d" % (vid, snap.sid, kind, snap.stored, snap.savings))

    def do_restore(self, tokens, out):
        if len(tokens) != 3:
            out.append(ERR_ARGS)
            return
        vid = tokens[1]
        vol = self.vault.find(vid)
        if vol is None:
            out.append(ERR_NOTFOUND)
            return
        sid = algo.valid_int(tokens[2])
        if sid is None or sid < 1 or sid > len(vol.snaps):
            out.append(ERR_SNAP)
            return
        snap = vol.snaps[sid - 1]
        cost = algo.restore_cost(vol.snaps, sid)
        ck = algo.checksum(cost, snap.logical)
        ok = 1 if snap.stored > 0 or snap.kind == "full" else 0
        out.append("RESTORE %s S%d cost=%d kind=%s ok=%d ck=%d" % (vid, sid, cost, snap.kind, ok, ck))

    def do_undo(self, tokens, out):
        if len(tokens) != 1:
            out.append(ERR_ARGS)
            return
        record = self.vault.pop_history()
        if record is None:
            out.append("UNDO empty")
            return
        op = record[0]
        vid = record[1]
        vol = self.vault.find(vid)
        if vol is None:
            out.append("UNDO failed")
            return
        if op == "CREATE":
            del self.vault.volumes[vid]
            out.append("UNDO ok")
        elif op == "BACKUP" or op == "SNAP":
            while len(vol.snaps) >= record[2]:
                vol.snaps.pop()
            out.append("UNDO ok")
        else:
            out.append("UNDO failed")

    def do_list(self, tokens, out):
        if len(tokens) != 3:
            out.append(ERR_ARGS)
            return
        vid = tokens[1]
        vol = self.vault.find(vid)
        if vol is None:
            out.append(ERR_NOTFOUND)
            return
        limit = algo.valid_int(tokens[2])
        if limit is None:
            out.append(ERR_RANGE)
            return
        cap = algo.limit_clamp(limit)
        if cap is None:
            out.append(ERR_RANGE)
            return
        logical, stored = vol.totals()
        out.append("LIST %s n=%d total=%d stored=%d" % (vid, len(vol.snaps), logical, stored))
        shown = 0
        idx = len(vol.snaps) - 1
        while idx >= 0 and shown < cap:
            s = vol.snaps[idx]
            out.append("  S%d kind=%s label=%s stored=%d saving=%d" % (s.sid, s.kind, s.label(), s.stored, s.savings))
            idx -= 1
            shown += 1
        if shown < len(vol.snaps):
            out.append("  ... %d more" % (len(vol.snaps) - shown))

    def do_stats(self, tokens, out):
        if len(tokens) != 1:
            out.append(ERR_ARGS)
            return
        vols = self.vault.sorted_volumes()
        logical = 0
        stored = 0
        best = algo.rank_best(vols)
        for v in vols:
            l, s = v.totals()
            logical += l
            stored += s
        best_id = best.vid if best is not None else "-"
        out.append("STATS volumes=%d snaps=%d logical=%d stored=%d best=%s" % (len(vols), self.vault.total_snaps(), logical, stored, best_id))
        for v in vols:
            l, s = v.totals()
            mark = "*" if best is not None and v.vid == best.vid else "-"
            out.append("  %s name=%s comp=%d snaps=%d logical=%d saving=%d %s" % (v.vid, v.name, v.comp, len(v.snaps), l, l - s, mark))
