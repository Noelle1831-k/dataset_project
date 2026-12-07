"""Transaction journal with reverse-order rollback replay."""

from domain import OPEN


class JournalLog:
    """Append-only log of mutations with their inverse description."""

    def __init__(self):
        self.entries = []

    def record_register(self, asset_id):
        self.entries.append(("register", asset_id, None))

    def record_finding(self, asset_id, cve):
        self.entries.append(("finding", asset_id, cve))

    def record_patch(self, asset_id, cve):
        self.entries.append(("patch", asset_id, cve))

    def size(self):
        return len(self.entries)

    def undo_last(self, registry):
        """Replay the inverse of the newest entry; False when empty."""
        if not self.entries:
            return False
        kind, asset_id, cve = self.entries.pop()
        if kind == "register":
            registry.remove_asset(asset_id)
            return True
        if kind == "finding":
            registry.detach(asset_id, cve)
            return True
        asset = registry.find(asset_id)
        if asset is not None and cve in asset.findings:
            asset.findings[cve].status = OPEN
            return True
        return False

    def rollback(self, registry, count):
        """Undo up to `count` entries and return how many were replayed."""
        done = 0
        while done < count:
            if not self.undo_last(registry):
                break
            done += 1
        return done
