"""Domain entities, protocol bounds and invariant checks."""
from dataclasses import dataclass, field
from lexer import parse_int, parse_word


class DomainError(Exception):
    """A domain rule failed; the code is printed without a process failure."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Plan:
    seq: int
    game_id: str
    players: int
    minutes: int
    complexity: int


@dataclass
class Game:
    game_id: str
    name: str
    min_players: int
    max_players: int
    minutes: int
    complexity: int


@dataclass
class Event:
    event_id: str
    name: str
    day: int
    duration: int
    capacity: int
    attendees: list = field(default_factory=list)
    plans: list = field(default_factory=list)


def event_from_fields(fields):
    """Build a validated event from decoded command fields."""
    event_id = parse_word(fields["id"])
    name = parse_word(fields["name"])
    day = parse_int(fields["day"], 1, 365)
    duration = parse_int(fields["duration"], 1, 720)
    capacity = parse_int(fields["capacity"], 1, 64)
    return Event(event_id, name, day, duration, capacity)


def game_from_fields(fields):
    """Build a validated catalog game, including its player range."""
    game_id = parse_word(fields["id"])
    name = parse_word(fields["name"])
    minimum = parse_int(fields["min"], 1, 32)
    maximum = parse_int(fields["max"], 1, 32)
    if maximum < minimum:
        raise DomainError("BAD_ARG")
    minutes = parse_int(fields["minutes"], 1, 600)
    complexity = parse_int(fields["complexity"], 1, 5)
    return Game(game_id, name, minimum, maximum, minutes, complexity)


def add_attendee(event, player):
    """Apply the capacity and uniqueness invariant to an event."""
    if len(event.attendees) >= event.capacity:
        raise DomainError("CAPACITY")
    if player in event.attendees:
        raise DomainError("DUPLICATE_PLAYER")
    event.attendees.append(player)


def remove_attendee(event, player):
    """Remove an attendee or report the missing membership."""
    if player not in event.attendees:
        raise DomainError("MISSING_ATTENDEE")
    event.attendees.remove(player)


def validate_plan(event, game):
    """Check range, duration, presence and one-game-per-event policy."""
    if not event.attendees:
        raise DomainError("PLAYER_RANGE")
    players = len(event.attendees)
    if players < game.min_players or players > game.max_players:
        raise DomainError("PLAYER_RANGE")
    if game.minutes > event.duration:
        raise DomainError("DURATION")
    if any(plan.game_id == game.game_id for plan in event.plans):
        raise DomainError("GAME_PLANNED")
    return players
