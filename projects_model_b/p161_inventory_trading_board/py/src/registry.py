"""Indexed player/listing repositories with aggregate board counters."""

import metrics


class Registry:
    def __init__(self):
        self.players = {}
        self.listings = {}
        self.counter = {"posted": 0, "removed": 0, "trades": 0, "gmv": 0, "fees": 0}

    def player(self, pid):
        return self.players.get(pid)

    def listing(self, lid):
        return self.listings.get(lid)

    def add_player(self, player):
        self.players[player["id"]] = player

    def add_listing(self, listing):
        self.listings[listing["id"]] = listing
        self.counter["posted"] += 1

    def drop_listing(self, lid):
        # Deletion is silent; callers own the removed/sold-out counters.
        if lid in self.listings:
            del self.listings[lid]
            return True
        return False

    def player_count(self):
        return len(self.players)

    def listing_count(self):
        return len(self.listings)

    def snapshot(self):
        # Full structural copy: journal snapshots must be independent.
        players = {}
        for pid, player in self.players.items():
            players[pid] = dict(player)
        listings = {}
        for lid, listing in self.listings.items():
            listings[lid] = dict(listing)
        return {
            "players": players,
            "listings": listings,
            "counter": dict(self.counter),
        }

    def restore(self, snap):
        self.players = snap["players"]
        self.listings = snap["listings"]
        self.counter = snap["counter"]

    def mean_bps(self, pid):
        player = self.players.get(pid)
        if player is None:
            return 0
        return metrics.rating_bps(player["rating_sum"], player["rating_count"])
