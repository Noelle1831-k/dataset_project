"""LIFO mutation history with inverse-state replay."""

MAX_HISTORY = 4096


class History:
    def __init__(self):
        self.actions = []

    def record(self, kind, song_id, index=0, old_text=""):
        if len(self.actions) >= MAX_HISTORY:
            self.actions.pop(0)
        self.actions.append((kind, song_id, index, old_text))

    def empty(self):
        return len(self.actions) == 0

    def undo(self, store):
        if not self.actions:
            return "ERR EMPTY_HISTORY"
        kind, song_id, index, old_text = self.actions.pop()
        song = store.find(song_id)
        if kind == "CREATE":
            store.drop(song_id)
        elif kind == "ADD":
            if song is None:
                return "ERR NO_SONG"
            store.pop_last(song)
        elif kind == "SET":
            if song is None:
                return "ERR NO_SONG"
            store.set_line(song, index, old_text)
        elif kind == "DEL":
            if song is None:
                return "ERR NO_SONG"
            store.insert_line(song, index, old_text)
        else:
            return "ERR CMD"
        return "OK UNDO " + kind + " " + song_id
