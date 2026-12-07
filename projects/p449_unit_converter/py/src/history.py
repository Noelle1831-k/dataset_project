"""Undo log for registry mutations plus the conversion record journal."""

CONV_LIMIT = 50


class History:
    def __init__(self):
        self.log = []
        self.convs = []
        self.undone = 0

    def record_define(self, rec):
        self.log.append({"kind": "define", "rec": dict(rec)})

    def record_remove(self, rec):
        self.log.append({"kind": "remove", "rec": dict(rec)})

    def record_conv(self, src, dst, value, out):
        self.convs.append({"src": src, "dst": dst, "value": value, "out": out})
        if len(self.convs) > CONV_LIMIT:
            self.convs.pop(0)

    def undo(self, store, count):
        available = len(self.log)
        take = count
        if take > available:
            take = available
        done = 0
        while done < take:
            entry = self.log.pop()
            rec = entry["rec"]
            if entry["kind"] == "define":
                store.delete(rec["name"])
            else:
                store.insert(
                    rec["name"], rec["dim"], rec["factor"], rec["offset"], False
                )
            done += 1
            self.undone += 1
        return done

    def recent(self, count):
        total = len(self.convs)
        take = count
        if take > total:
            take = total
        out = []
        index = total - 1
        while index >= 0 and len(out) < take:
            out.append(self.convs[index])
            index -= 1
        return out

    def conv_count(self):
        return len(self.convs)
