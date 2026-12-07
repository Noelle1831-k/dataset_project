"""Stateful roster operations and rollback policy."""
from domain import parse_record, parse_register, parse_update
from journal import JournalLog, parse_rollback
from lexer import ProtocolError, ident, reject_unknown, require
from registry import Registry


class OperationEngine:
    """Applies validated mutations, capturing state before every success."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, fields):
        player = parse_register(fields)
        if self.registry.has(player.player_id):
            raise ProtocolError("DUPLICATE", "id=" + player.player_id)
        self.journal.capture(self.registry)
        self.registry.add(player)
        return "OK REGISTER id={} players={}".format(player.player_id, self.registry.count())

    def record(self, fields):
        values = parse_record(fields)
        player = self.registry.get(values["id"])
        if player is None:
            raise ProtocolError("NOT_FOUND", "id=" + values["id"])
        self.journal.capture(self.registry)
        player.games += 1
        player.points += values["points"]
        player.assists += values["assists"]
        player.minutes += values["minutes"]
        if values["result"] == "win":
            player.wins += 1
        elif values["result"] == "draw":
            player.draws += 1
        return "OK RECORD id={} games={} wins={} points={} assists={} minutes={}".format(
            player.player_id, player.games, player.wins, player.points,
            player.assists, player.minutes)

    def update(self, fields):
        player_id, changes = parse_update(fields)
        player = self.registry.get(player_id)
        if player is None:
            raise ProtocolError("NOT_FOUND", "id=" + player_id)
        self.journal.capture(self.registry)
        for key in ("name", "team", "rating"):
            if key in changes:
                setattr(player, key, changes[key])
        return "OK UPDATE id={} name={} team={} rating={}".format(
            player.player_id, player.name, player.team, player.rating)

    def remove(self, fields):
        require(fields, ("id",))
        reject_unknown(fields, ("id",))
        player_id = ident(fields["id"], "id", 16)
        player = self.registry.get(player_id)
        if player is None:
            raise ProtocolError("NOT_FOUND", "id=" + player_id)
        self.journal.capture(self.registry)
        self.registry.remove(player_id)
        return "OK REMOVE id={} players={}".format(player_id, self.registry.count())

    def rollback(self, fields):
        steps = parse_rollback(fields)
        remaining = self.journal.rewind(self.registry, steps)
        return "OK ROLLBACK steps={} history={}".format(steps, remaining)
