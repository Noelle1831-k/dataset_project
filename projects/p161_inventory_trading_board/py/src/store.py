"""Domain entities, board containers, and complete snapshot cloning."""


class Player:
    """A marketplace participant with persistent balances and ratings."""

    def __init__(self, pid, gold):
        self.pid = pid
        self.gold = gold
        self.revenue = 0
        self.spent = 0
        self.trades = 0
        self.rating_sum = 0
        self.rating_count = 0

    def avg_x100(self):
        if self.rating_count == 0:
            return 0
        return (self.rating_sum * 100) // self.rating_count

    def clone(self):
        copy = Player(self.pid, self.gold)
        copy.revenue = self.revenue
        copy.spent = self.spent
        copy.trades = self.trades
        copy.rating_sum = self.rating_sum
        copy.rating_count = self.rating_count
        return copy


class Listing:
    """One advertised inventory stack."""

    def __init__(self, item_id, owner, name, category, price, qty):
        self.item_id = item_id
        self.owner = owner
        self.name = name
        self.category = category
        self.price = price
        self.qty = qty

    def active(self):
        return self.qty > 0

    def clone(self):
        return Listing(self.item_id, self.owner, self.name,
                       self.category, self.price, self.qty)


class Board:
    """All mutable marketplace state plus starting player configuration."""

    def __init__(self, start_gold=1000):
        self.start_gold = start_gold
        self.players = {}
        self.listings = {}
        self.next_trade = 1
        self.trade_count = 0
        self.volume = 0

    def reset(self, start_gold):
        self.start_gold = start_gold
        self.players = {}
        self.listings = {}
        self.next_trade = 1
        self.trade_count = 0
        self.volume = 0

    def ensure_player(self, pid):
        player = self.players.get(pid)
        if player is None:
            player = Player(pid, self.start_gold)
            self.players[pid] = player
        return player

    def get_listing(self, item_id):
        return self.listings.get(item_id)

    def add_listing(self, listing):
        self.listings[listing.item_id] = listing

    def remove_listing(self, item_id):
        if item_id in self.listings:
            del self.listings[item_id]
            return True
        return False

    def active_listings(self):
        result = []
        for listing in self.listings.values():
            if listing.active():
                result.append(listing)
        return result

    def snapshot(self):
        players = {}
        for pid, player in self.players.items():
            players[pid] = player.clone()
        listings = {}
        for item_id, listing in self.listings.items():
            listings[item_id] = listing.clone()
        return {
            "players": players,
            "listings": listings,
            "next_trade": self.next_trade,
            "trade_count": self.trade_count,
            "volume": self.volume,
        }

    def restore(self, snap):
        self.players = {}
        for pid, player in snap["players"].items():
            self.players[pid] = player.clone()
        self.listings = {}
        for item_id, listing in snap["listings"].items():
            self.listings[item_id] = listing.clone()
        self.next_trade = snap["next_trade"]
        self.trade_count = snap["trade_count"]
        self.volume = snap["volume"]
