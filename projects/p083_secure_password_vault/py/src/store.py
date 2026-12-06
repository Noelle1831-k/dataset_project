"""Entity containers, id allocation and capacity bookkeeping."""

MAX_VAULTS = 8
MAX_PER_VAULT = 200
MAX_ENTRIES = 400


class Entry:
    __slots__ = ("eid", "vault", "site", "password", "score", "grade")

    def __init__(self, eid, vault, site, password, score, grade):
        self.eid = eid
        self.vault = vault
        self.site = site
        self.password = password
        self.score = score
        self.grade = grade

    def snapshot(self):
        return (self.eid, self.vault, self.site, self.password, self.score, self.grade)


class Vault:
    __slots__ = ("name", "entry_ids")

    def __init__(self, name):
        self.name = name
        self.entry_ids = []


class Store:
    def __init__(self):
        self.vaults = {}
        self.entries = {}
        self.next_id = 1
        self.gen_seq = 0

    def find_vault(self, name):
        return self.vaults.get(name)

    def create_vault(self, name):
        vault = Vault(name)
        self.vaults[name] = vault
        return vault

    def find_entry(self, eid):
        return self.entries.get(eid)

    def has_site(self, vault, site):
        for eid in vault.entry_ids:
            entry = self.entries.get(eid)
            if entry is not None and entry.site == site:
                return True
        return False

    def room_in_vault(self, vault):
        return len(vault.entry_ids) < MAX_PER_VAULT

    def total_entries(self):
        return len(self.entries)

    def insert_entry(self, vault, site, password, score, grade):
        eid = self.next_id
        self.next_id = eid + 1
        entry = Entry(eid, vault.name, site, password, score, grade)
        self.entries[eid] = entry
        vault.entry_ids.append(eid)
        return entry

    def drop_entry(self, eid):
        entry = self.entries.pop(eid, None)
        if entry is None:
            return None
        vault = self.vaults.get(entry.vault)
        if vault is not None and eid in vault.entry_ids:
            vault.entry_ids.remove(eid)
        return entry

    def restore_entry(self, snap):
        eid, vault_name, site, password, score, grade = snap
        vault = self.vaults.get(vault_name)
        if vault is None:
            return None
        entry = Entry(eid, vault_name, site, password, score, grade)
        self.entries[eid] = entry
        vault.entry_ids.append(eid)
        if eid >= self.next_id:
            self.next_id = eid + 1
        return entry

    def vault_entries(self, name):
        vault = self.vaults.get(name)
        if vault is None:
            return []
        result = []
        for eid in vault.entry_ids:
            entry = self.entries.get(eid)
            if entry is not None:
                result.append(entry)
        return result

    def all_entries(self):
        return [self.entries[eid] for eid in sorted(self.entries)]
