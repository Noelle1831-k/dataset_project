"""Stateful booking, policy settlement, and rollback operations."""
from domain import DomainError, MAX_ARTISTS, build_artist, clamp, parse_status
from lexer import LexError, reject_unknown, require_args


class OperationEngine:
    """Command implementations that mutate a Repository through a JournalLog."""

    def __init__(self, repository, journal):
        self.repo = repository
        self.journal = journal

    def _ready(self):
        if not self.repo.initialized:
            raise DomainError("STATE")

    def init(self, parsed):
        reject_unknown(parsed, {"budget", "capacity", "weather", "competition"})
        require_args(parsed, ("budget", "capacity", "weather", "competition"))
        budget = parsed.integer("budget", 0, 1_000_000_000)
        capacity = parsed.integer("capacity", 1, 1_000_000)
        weather = parsed.integer("weather", 0, 100)
        competition = parsed.integer("competition", 0, 100)
        self.repo.reset(budget, capacity, weather, competition)
        self.journal.reset()
        self.journal.record("INIT", f"capacity={capacity}")
        return [f"OK INIT budget={budget} capacity={capacity} weather={weather} competition={competition}"]

    def book(self, parsed):
        self._ready()
        reject_unknown(parsed, {"id", "name", "genre", "fee", "draw"})
        require_args(parsed, ("id", "name", "genre", "fee", "draw"))
        fee = parsed.integer("fee", 0, 1_000_000_000)
        draw = parsed.integer("draw", 0, 10_000_000)
        artist = build_artist(parsed.get("id"), parsed.get("name"), parsed.get("genre"), fee, draw)
        if self.repo.find(artist.artist_id) is not None:
            raise DomainError("DUPLICATE")
        if self.repo.lineup >= MAX_ARTISTS:
            raise DomainError("LIMIT")
        self.journal.capture(self.repo)
        self.repo.add(artist)
        self.journal.record("BOOK", f"id={artist.artist_id}")
        return [f"OK BOOK id={artist.artist_id} lineup={self.repo.lineup}"]

    def update(self, parsed):
        self._ready()
        reject_unknown(parsed, {"id", "fee", "draw", "status"})
        require_args(parsed, ("id",))
        artist = self.repo.find(parsed.get("id"))
        if artist is None:
            raise DomainError("NOT_FOUND")
        changes = {}
        if parsed.has("fee"):
            changes["fee"] = parsed.integer("fee", 0, 1_000_000_000)
        if parsed.has("draw"):
            changes["draw"] = parsed.integer("draw", 0, 10_000_000)
        if parsed.has("status"):
            changes["status"] = parse_status(parsed.get("status"))
        if not changes:
            raise LexError("ARG")
        self.journal.capture(self.repo)
        for key, value in changes.items():
            setattr(artist, key, value)
        self.journal.record("UPDATE", f"id={artist.artist_id}")
        return [f"OK UPDATE id={artist.artist_id} fee={artist.fee} draw={artist.draw} status={artist.status}"]

    def remove(self, parsed):
        self._ready()
        reject_unknown(parsed, {"id"})
        require_args(parsed, ("id",))
        artist_id = parsed.get("id")
        if self.repo.find(artist_id) is None:
            raise DomainError("NOT_FOUND")
        self.journal.capture(self.repo)
        self.repo.remove(artist_id)
        self.journal.record("REMOVE", f"id={artist_id}")
        return [f"OK REMOVE id={artist_id} lineup={self.repo.lineup}"]

    def run(self, parsed):
        self._ready()
        reject_unknown(parsed, {"tickets", "price", "promo"})
        require_args(parsed, ("tickets", "price", "promo"))
        tickets = parsed.integer("tickets", 0, 1_000_000)
        price = parsed.integer("price", 0, 1000)
        promo = parsed.integer("promo", 0, 1_000_000)
        active = self.repo.active()
        if not active:
            raise DomainError("EMPTY")
        self.journal.capture(self.repo)
        draw = self.repo.active_sum("draw")
        factor = 100 + self.repo.weather - self.repo.competition
        demand = (draw * factor) // 100 + promo * 5
        attendance = min(self.repo.capacity, tickets, demand)
        revenue = attendance * price
        cost = self.repo.active_sum("fee") + promo * 3 + attendance * 2
        profit = revenue - cost
        self.repo.budget += profit
        self.repo.total_revenue += revenue
        self.repo.total_cost += cost
        self.repo.day += 1
        self.repo.last_attendance = attendance
        ratio = (attendance * 100) // self.repo.capacity
        genres = self.repo.genre_count()
        satisfaction = 40 + self.repo.weather // 2 - self.repo.competition // 3
        satisfaction += min(30, genres * 6) + min(20, ratio // 5)
        satisfaction = clamp(satisfaction, 0, 100)
        self.repo.last_satisfaction = satisfaction
        if self.repo.budget < 0:
            alert = "bankrupt"
        elif satisfaction < 40:
            alert = "risk"
        elif attendance == self.repo.capacity:
            alert = "soldout"
        elif self.repo.competition >= 70:
            alert = "competition"
        else:
            alert = "none"
        self.journal.record("RUN", f"day={self.repo.day}")
        return [f"OK RUN day={self.repo.day} attendance={attendance} revenue={revenue} "
                f"cost={cost} profit={profit} budget={self.repo.budget} "
                f"satisfaction={satisfaction} alert={alert}"]

    def rollback(self, parsed):
        self._ready()
        reject_unknown(parsed, {"steps"})
        require_args(parsed, ("steps",))
        steps = parsed.integer("steps", 1, 1024)
        try:
            self.journal.rollback(self.repo, steps)
        except DomainError:
            raise DomainError("ROLLBACK")
        self.journal.record("ROLLBACK", f"steps={steps}")
        return [f"OK ROLLBACK steps={steps} day={self.repo.day} "
                f"lineup={self.repo.lineup} budget={self.repo.budget}"]
