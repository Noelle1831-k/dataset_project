"""Indexed in-memory site repository with snapshot support."""
from domain import copy_site

class Registry:
    def __init__(self):
        self.sites = {}

    def add(self, site):
        if site.sid in self.sites:
            return False
        self.sites[site.sid] = site
        return True

    def get(self, sid):
        return self.sites.get(sid)

    def remove(self, sid):
        if sid not in self.sites:
            return False
        del self.sites[sid]
        return True

    def items(self):
        return list(self.sites.values())

    def size(self):
        return len(self.sites)

    def snapshot(self):
        return {sid: copy_site(site) for sid, site in self.sites.items()}

    def restore(self, data):
        self.sites = {sid: copy_site(site) for sid, site in data.items()}
