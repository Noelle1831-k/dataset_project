class History:
    def __init__(self):
        self.entries = []

    def record(self, action, before, task_id):
        saved = None if before is None else before.clone()
        self.entries.append({"action": action, "before": saved, "id": task_id})

    def empty(self):
        return len(self.entries) == 0

    def undo(self, store, parts):
        if len(parts) != 1:
            return "ERR ARGS"
        if self.empty():
            return "ERR NO_HISTORY"
        entry = self.entries.pop()
        action = entry["action"]
        task_id = entry["id"]
        if action == "ADD":
            store.remove(task_id)
        else:
            before = entry["before"]
            if before is not None:
                store.insert(before.clone())
        return "OK UNDO " + action + " " + task_id
