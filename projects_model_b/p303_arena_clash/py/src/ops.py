"""Stateful arena operations and combat policy enforcement."""
from domain import ACTIVE, DOWN, MAX_DAMAGE, Counters, build_player
from journal import JournalLog
from registry import Registry


class OperationEngine:
    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.counters = Counters()
        self.mode = "team"
        self.limit = 8

    def _save(self):
        self.journal.push(self.registry.snapshot(), self.counters)

    def init(self, mode, limit):
        self.mode = mode
        self.limit = 2 if mode == "duel" else limit
        self.registry = Registry()
        self.journal = JournalLog()
        self.counters = Counters()
        return True, "OK INIT mode=" + mode + " limit=" + str(self.limit)

    def register(self, pid, hero, team, attack, defense):
        if len(self.registry.players) >= self.limit:
            return False, "ERR ARENA_FULL"
        if self.registry.find(pid) is not None:
            return False, "ERR DUPLICATE"
        self._save()
        player = build_player(pid, hero, team, attack, defense)
        self.registry.add(player)
        self.counters.total_registered += 1
        self.journal.record("REGISTER id=" + pid)
        return True, "OK REGISTER id=" + pid + " hp=" + str(player.max_hp)

    def strike(self, attacker, target, power):
        source = self.registry.find(attacker)
        victim = self.registry.find(target)
        if source is None or victim is None:
            return False, "ERR NOT_FOUND"
        if source.pid == victim.pid:
            return False, "ERR SELF_TARGET"
        if source.status != ACTIVE:
            return False, "ERR ATTACKER_DOWN"
        if victim.status != ACTIVE:
            return False, "ERR TARGET_DOWN"
        if source.team == victim.team:
            return False, "ERR FRIENDLY_FIRE"
        self._save()
        raw = source.attack + power - victim.defense
        damage = min(MAX_DAMAGE, max(1, raw))
        victim.hp = max(0, victim.hp - damage)
        source.damage += damage
        self.counters.total_strikes += 1
        self.counters.total_damage += damage
        if victim.hp == 0:
            victim.status = DOWN
            source.wins += 1
            victim.losses += 1
            self.counters.knockouts += 1
        self.journal.record("STRIKE " + attacker + ">" + target)
        return True, ("OK STRIKE attacker=" + attacker + " target=" + target +
                      " damage=" + str(damage) + " hp=" + str(victim.hp) +
                      " status=" + victim.status)

    def remove(self, pid):
        player = self.registry.find(pid)
        if player is None:
            return False, "ERR NOT_FOUND"
        self._save()
        self.registry.remove(pid)
        self.counters.total_removed += 1
        self.journal.record("REMOVE id=" + pid)
        return True, ("OK REMOVE id=" + pid + " roster=" +
                      str(len(self.registry.players)))

    def rollback(self, steps):
        snapshot = self.journal.rewind(steps)
        if snapshot is None:
            return False, "ERR ROLLBACK_RANGE"
        self.registry.restore(snapshot["players"])
        self.counters = snapshot["counters"]
        return True, ("OK ROLLBACK steps=" + str(steps) + " roster=" +
                      str(len(self.registry.players)) + " journal=" +
                      str(self.journal.history_size()))
