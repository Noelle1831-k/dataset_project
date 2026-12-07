"""Undo stack storing inverse operations for successful mutations."""

from store import copy_tile


class History:
    def __init__(self):
        self.records = []

    def clear(self):
        self.records = []

    def size(self):
        return len(self.records)

    def record_place_new(self, tile_id, previous):
        self.records.append({
            "kind": "place_new",
            "id": tile_id,
        })

    def record_place_update(self, tile_id, previous):
        self.records.append({
            "kind": "place_update",
            "id": tile_id,
            "tile": copy_tile(previous),
        })

    def record_remove(self, tile_id, previous):
        self.records.append({
            "kind": "remove",
            "id": tile_id,
            "tile": copy_tile(previous),
        })

    def undo(self, store):
        if len(self.records) == 0:
            return "ERR NO_HISTORY"
        record = self.records.pop()
        kind = record["kind"]
        tile_id = record["id"]
        if kind == "place_new":
            store.erase(tile_id)
            return "OK UNDO PLACE {}".format(tile_id)
        if kind == "place_update":
            store.replace(record["tile"])
            return "OK UNDO PLACE {}".format(tile_id)
        if kind == "remove":
            store.insert(record["tile"])
            return "OK UNDO REMOVE {}".format(tile_id)
        return "ERR NO_HISTORY"
