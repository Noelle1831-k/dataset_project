"""Entity containers and indexed lookup for the analyzer state."""


class Asset:
    def __init__(self, aid, name, tier):
        self.aid = aid
        self.name = name
        self.tier = tier


class Vuln:
    def __init__(self, vid, aid, severity, score_bp):
        self.vid = vid
        self.aid = aid
        self.severity = severity
        self.score_bp = score_bp
        self.patched = 0


class Store:
    def __init__(self):
        self.assets = {}
        self.vulns = {}

    def reset(self):
        self.assets = {}
        self.vulns = {}

    def add_asset(self, asset):
        if asset.aid in self.assets:
            return False
        self.assets[asset.aid] = asset
        return True

    def add_vuln(self, vuln):
        if vuln.vid in self.vulns:
            return False
        self.vulns[vuln.vid] = vuln
        return True

    def asset(self, aid):
        return self.assets.get(aid)

    def vuln(self, vid):
        return self.vulns.get(vid)

    def drop_asset(self, aid):
        return self.assets.pop(aid, None)

    def drop_vuln(self, vid):
        return self.vulns.pop(vid, None)

    def asset_ids(self):
        ids = sorted(self.assets.keys())
        return ids

    def vuln_ids(self):
        ids = sorted(self.vulns.keys())
        return ids

    def asset_count(self):
        return len(self.assets)

    def vuln_count(self):
        return len(self.vulns)
