"""LIFO undo stack storing inverse transitions and replaying them."""


class UndoStack:
    def __init__(self):
        self.entries = []

    def push(self, kind, ident):
        self.entries.append((kind, ident))

    def depth(self):
        return len(self.entries)

    def peek(self):
        if len(self.entries) == 0:
            return None
        return self.entries[-1]

    def undo(self, store):
        if len(self.entries) == 0:
            return "ERR NOHIST"
        kind, ident = self.entries.pop()
        if kind == "ASSET":
            store.drop_asset(ident)
        elif kind == "VULN":
            store.drop_vuln(ident)
        elif kind == "PATCH":
            vuln = store.vuln(ident)
            if vuln is not None:
                vuln.patched = 0
        return "OK UNDO " + kind + " " + ident
