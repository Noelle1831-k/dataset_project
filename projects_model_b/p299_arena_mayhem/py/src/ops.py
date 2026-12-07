"""Stateful arena operations, validation policy and combat triggers."""

from domain import ALIVE, MAX_ARMOR, MAX_ATK, MAX_PLAYERS, TEAMS, WEAPONS, build_player, mark_downed
from lexer import ParseError, as_choice, as_int, ensure_opts, valid_name


class OperationEngine:
    """Apply validated commands and checkpoint every successful mutation."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal
        self.tick = 0

    def _living(self, pid):
        player = self.registry.get(pid)
        if player is None:
            raise ParseError("NOT_FOUND")
        if player.status != ALIVE:
            raise ParseError("STATE")
        return player

    def _commit(self, label):
        self.journal.push(self.registry.snapshot(), self.tick, label)
        self.tick += 1

    def register(self, opts):
        """Create one combatant from a strict four-field registration."""
        ensure_opts(opts, ("id", "name", "team", "weapon"), ("id", "name", "team", "weapon"))
        pid = as_int(opts, "id", 1, 999)
        name = opts["name"]
        team = as_choice(opts, "team", TEAMS)
        weapon = as_choice(opts, "weapon", tuple(WEAPONS))
        if not valid_name(name):
            raise ParseError("ARG")
        if self.registry.count() >= MAX_PLAYERS:
            raise ParseError("FULL")
        if self.registry.contains_id(pid) or self.registry.contains_name(name):
            raise ParseError("EXISTS")
        self.journal.push(self.registry.snapshot(), self.tick, "REGISTER")
        self.registry.add(build_player(pid, name, team, weapon))
        return "OK REGISTER id={} name={} tick={} players={}".format(
            pid, name, self.tick, self.registry.count()
        )

    def act(self, opts):
        """Dispatch fire, heal or guard after shared actor validation."""
        ensure_opts(opts, ("id", "action", "target", "amount"), ("id", "action"))
        pid = as_int(opts, "id", 1, 999)
        action = as_choice(opts, "action", ("fire", "heal", "guard"))
        actor = self._living(pid)
        if action == "fire":
            ensure_opts(opts, ("id", "action", "target"), ("id", "action", "target"))
            target_id = as_int(opts, "target", 1, 999)
            if target_id == pid:
                raise ParseError("TARGET")
            target = self.registry.get(target_id)
            if target is None:
                raise ParseError("NOT_FOUND")
            if target.status != ALIVE:
                raise ParseError("STATE")
            damage = actor.atk - target.armor
            if damage < 1:
                damage = 1
            self._commit("ACT_FIRE")
            target.hp -= damage
            downed = 0
            if target.hp <= 0:
                mark_downed(target)
                downed = 1
                actor.score += 300
                actor.kills += 1
                actor.credits += 40
            actor.score += damage * 10
            actor.credits += damage * 2
            return (
                "OK ACT id={} action=fire target={} damage={} target_hp={} "
                "downed={} tick={} score={}"
            ).format(pid, target_id, damage, target.hp, downed, self.tick, actor.score)
        ensure_opts(opts, ("id", "action", "amount"), ("id", "action", "amount"))
        amount = as_int(opts, "amount", 1, 30)
        if action == "heal":
            amount = min(amount, 30)
            healed = min(amount, actor.max_hp - actor.hp)
            self._commit("ACT_HEAL")
            actor.hp += healed
            return "OK ACT id={} action=heal amount={} healed={} hp={} tick={}".format(
                pid, amount, healed, actor.hp, self.tick
            )
        if amount > 10:
            raise ParseError("RANGE")
        if actor.armor + amount > MAX_ARMOR:
            raise ParseError("LIMIT")
        self._commit("ACT_GUARD")
        actor.armor += amount
        return "OK ACT id={} action=guard amount={} armor={} tick={}".format(
            pid, amount, actor.armor, self.tick
        )

    def upgrade(self, opts):
        """Spend credits on a capped attack or armor increment."""
        ensure_opts(opts, ("id", "stat", "amount"), ("id", "stat", "amount"))
        pid = as_int(opts, "id", 1, 999)
        stat = as_choice(opts, "stat", ("atk", "armor"))
        amount = as_int(opts, "amount", 1, 10)
        actor = self._living(pid)
        cost = amount * 12
        if actor.credits < cost:
            raise ParseError("FUNDS")
        ceiling = MAX_ATK if stat == "atk" else MAX_ARMOR
        current = actor.atk if stat == "atk" else actor.armor
        if current + amount > ceiling:
            raise ParseError("LIMIT")
        self._commit("UPGRADE")
        actor.credits -= cost
        if stat == "atk":
            actor.atk += amount
            value = actor.atk
        else:
            actor.armor += amount
            value = actor.armor
        return "OK UPGRADE id={} stat={} amount={} value={} cost={} credits={} tick={}".format(
            pid, stat, amount, value, cost, actor.credits, self.tick
        )

    def rollback(self, opts):
        """Replay the arena backwards by an explicit number of mutations."""
        ensure_opts(opts, ("steps",), ("steps",))
        steps = as_int(opts, "steps", 1, 20)
        roster, tick = self.journal.rollback(steps)
        self.registry.restore(roster)
        self.tick = tick
        return "OK ROLLBACK steps={} tick={} players={}".format(
            steps, self.tick, self.registry.count()
        )
