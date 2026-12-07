"""Stateful event, attendance and planning operations."""
from domain import (
    DomainError,
    Plan,
    add_attendee,
    event_from_fields,
    game_from_fields,
    remove_attendee,
    validate_plan,
)
from lexer import parse_int, parse_word, require_fields


class OperationEngine:
    """Applies protocol commands to a repository and its rollback journal."""

    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal

    def create_event(self, fields):
        require_fields(
            fields, ("id", "name", "day", "duration", "capacity")
        )
        event = event_from_fields(fields)
        self.repository.add_event(event)
        return [
            f"EVENT {event.event_id} day={event.day} "
            f"duration={event.duration} capacity={event.capacity}"
        ]

    def create_game(self, fields):
        require_fields(
            fields, ("id", "name", "min", "max", "minutes", "complexity")
        )
        game = game_from_fields(fields)
        self.repository.add_game(game)
        return [
            f"GAME {game.game_id} players={game.min_players}-"
            f"{game.max_players} minutes={game.minutes} "
            f"complexity={game.complexity}"
        ]

    def join(self, fields):
        require_fields(fields, ("event", "player"))
        event = self.repository.event(parse_word(fields["event"]))
        player = parse_word(fields["player"])
        add_attendee(event, player)
        return [f"JOIN {event.event_id} {player} attendees={len(event.attendees)}"]

    def plan(self, fields):
        require_fields(fields, ("event", "game"))
        event = self.repository.event(parse_word(fields["event"]))
        game = self.repository.game(parse_word(fields["game"]))
        players = validate_plan(event, game)
        seq = self.repository.next_sequence()
        plan = Plan(seq, game.game_id, players, game.minutes, game.complexity)
        event.plans.append(plan)
        self.journal.record_plan(event.event_id, plan)
        return [
            f"PLAN {event.event_id} seq={seq} game={game.game_id} "
            f"players={players} minutes={game.minutes}"
        ]

    def cancel(self, fields):
        require_fields(fields, ("event",), ("player", "seq"))
        event = self.repository.event(parse_word(fields["event"]))
        has_player = "player" in fields
        has_seq = "seq" in fields
        if has_player == has_seq:
            raise DomainError("BAD_ARG")
        if has_player:
            player = parse_word(fields["player"])
            remove_attendee(event, player)
            return [f"CANCEL {event.event_id} player={player} "
                    f"attendees={len(event.attendees)}"]
        seq = parse_int(fields["seq"], 1, 1000000000)
        match = next((p for p in event.plans if p.seq == seq), None)
        if match is None:
            raise DomainError("NOT_FOUND")
        event.plans.remove(match)
        self.journal.drop_plan(event.event_id, seq)
        return [f"CANCEL {event.event_id} plan={seq} plans={len(event.plans)}"]

    def undo(self, fields):
        require_fields(fields, ("event",))
        event = self.repository.event(parse_word(fields["event"]))
        plan = self.journal.undo_plan(event.event_id)
        if plan is None:
            raise DomainError("NO_PLAN")
        event.plans = [item for item in event.plans if item.seq != plan.seq]
        return [f"UNDO {event.event_id} seq={plan.seq}"]
