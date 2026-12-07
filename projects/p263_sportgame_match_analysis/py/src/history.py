class History:
    def __init__(self):
        self._entries = []

    def push(self, action, match_id, before, after):
        entry = {
            "action": action,
            "id": match_id,
            "before": before,
            "after": after,
        }
        self._entries.append(entry)

    def pop(self):
        if not self._entries:
            return None
        return self._entries.pop()

    def size(self):
        return len(self._entries)

    def last_action(self):
        if not self._entries:
            return "-"
        return self._entries[-1]["action"]
