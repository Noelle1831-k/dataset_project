"""Stateful operations: recruitment, exploration, combat, loot and rollback."""

import domain
import lexer
from journal import JournalLog
from registry import Repository
import search
import metrics


class OperationEngine:
    """Command interpreter owning the repository and the snapshot journal."""

    def __init__(self):
        self.repo = Repository()
        self.journal = JournalLog()
        self.started = False

    def apply(self, verb, pairs):
        """Dispatch one parsed command, returning (ok, lines)."""
        if verb == "INIT":
            return self._init(pairs)
        if not self.started:
            return False, ["ERR STATE"]
        if verb == "REGISTER":
            return self._register(pairs)
        if verb == "EXPLORE":
            return self._explore(pairs)
        if verb == "FIGHT":
            return self._fight(pairs)
        if verb == "LOOT":
            return self._loot(pairs)
        if verb == "ROLLBACK":
            return self._rollback(pairs)
        if verb == "REPORT":
            return self._report(pairs)
        return False, ["ERR SYNTAX"]

    def _init(self, pairs):
        if not lexer.check_keys(pairs, ("depth",)):
            return False, ["ERR ARG"]
        depth = 10
        if "depth" in pairs:
            depth, err = lexer.as_int(pairs["depth"])
            if err is not None or not lexer.in_range(depth, 1, domain.MAX_DEPTH):
                return False, ["ERR ARG"]
        self.repo.clear(depth)
        self.journal.reset(self.repo.export())
        self.started = True
        return True, ["OK INIT depth=%d seq=0" % depth]

    def _register(self, pairs):
        if not lexer.require_keys(pairs, ("name", "class")):
            return False, ["ERR ARG"]
        if not lexer.check_keys(pairs, ("name", "class")):
            return False, ["ERR ARG"]
        name = pairs["name"]
        if len(name) > 16 or "=" in name:
            return False, ["ERR ARG"]
        if not all(ch.isalnum() or ch in "_-." for ch in name):
            return False, ["ERR ARG"]
        klass, err = lexer.as_upper(pairs["class"])
        if err is not None or not domain.is_class(klass):
            return False, ["ERR ARG"]
        if self.repo.is_full():
            return False, ["ERR LIMIT"]
        hero = self.repo.add(name, klass)
        seq = self.journal.bump(self.repo.export())
        return True, ["OK REGISTER id=%d name=%s class=%s hp=%d seq=%d"
                      % (hero.hid, hero.name, hero.klass, hero.hp, seq)]

    def _explore(self, pairs):
        if not lexer.require_keys(pairs, ("id",)):
            return False, ["ERR ARG"]
        if not lexer.check_keys(pairs, ("id", "rooms")):
            return False, ["ERR ARG"]
        hid, err = lexer.as_int(pairs["id"])
        if err is not None:
            return False, ["ERR ARG"]
        rooms = 1
        if "rooms" in pairs:
            rooms, err = lexer.as_int(pairs["rooms"])
            if err is not None or not lexer.in_range(rooms, 1, 20):
                return False, ["ERR ARG"]
        hero = self.repo.get(hid)
        if hero is None:
            return False, ["ERR NOTFOUND"]
        room_yield = ((self.repo.depth * 7) + (hid * 3) + (rooms * 5)) % 11 + 1
        steps = min(rooms, self.repo.depth - hero.depth)
        if steps < 0:
            steps = 0
        gold = room_yield * steps
        hero.depth += steps
        hero.gold += gold
        hero.score += 6 * steps
        hero.hp = domain.clamp_hp(hero.hp - 2 * steps)
        ambush = 0
        if steps > 0 and (hero.depth + hid) % 3 == 0:
            ambush = 1
            hero.hp = domain.clamp_hp(hero.hp - (4 + hero.depth // 2))
            hero.score += 8
        seq = self.journal.bump(self.repo.export())
        lines = ["OK EXPLORE id=%d depth=%d rooms=%d gold=%d hp=%d ambush=%d seq=%d"
                 % (hid, hero.depth, steps, gold, hero.hp, ambush, seq)]
        return True, self._with_alert(hero, lines)

    def _fight(self, pairs):
        if not lexer.require_keys(pairs, ("id",)):
            return False, ["ERR ARG"]
        if not lexer.check_keys(pairs, ("id", "power")):
            return False, ["ERR ARG"]
        hid, err = lexer.as_int(pairs["id"])
        if err is not None:
            return False, ["ERR ARG"]
        power = 0
        if "power" in pairs:
            power, err = lexer.as_int(pairs["power"])
            if err is not None or not lexer.in_range(power, 0, 99):
                return False, ["ERR ARG"]
        hero = self.repo.get(hid)
        if hero is None:
            return False, ["ERR NOTFOUND"]
        monster = domain.monster_power(hero.depth, hid)
        attack = domain.attack_value(hero, power)
        if attack >= monster:
            hero.gold += 5 + hero.depth * 2
            hero.score += 20 + hero.depth * 3
            hero.hp = domain.clamp_hp(hero.hp - monster // 6)
            result = "WIN"
        else:
            hero.score += 5
            hero.hp = domain.clamp_hp(hero.hp - monster // 3)
            result = "LOSS"
        seq = self.journal.bump(self.repo.export())
        lines = ["OK FIGHT id=%d result=%s attack=%d monster=%d gold=%d hp=%d seq=%d"
                 % (hid, result, attack, monster, hero.gold, hero.hp, seq)]
        return True, self._with_alert(hero, lines)

    def _loot(self, pairs):
        if not lexer.require_keys(pairs, ("id",)):
            return False, ["ERR ARG"]
        if not lexer.check_keys(pairs, ("id", "amount")):
            return False, ["ERR ARG"]
        hid, err = lexer.as_int(pairs["id"])
        if err is not None:
            return False, ["ERR ARG"]
        amount = 0
        if "amount" in pairs:
            amount, err = lexer.as_int(pairs["amount"])
            if err is not None or not lexer.in_range(amount, 0, 500):
                return False, ["ERR ARG"]
        hero = self.repo.get(hid)
        if hero is None:
            return False, ["ERR NOTFOUND"]
        cap = self.repo.depth * 10 + 5
        award = amount if amount <= cap else cap
        hero.gold += award
        hero.score += award // 2
        seq = self.journal.bump(self.repo.export())
        return True, ["OK LOOT id=%d amount=%d gold=%d seq=%d"
                      % (hid, award, hero.gold, seq)]

    def _rollback(self, pairs):
        if not lexer.require_keys(pairs, ("to",)):
            return False, ["ERR ARG"]
        if not lexer.check_keys(pairs, ("to",)):
            return False, ["ERR ARG"]
        target, err = lexer.as_int(pairs["to"])
        if err is not None or not lexer.in_range(target, 0, self.journal.seq):
            return False, ["ERR ARG"]
        snapshot = self.journal.restore(target)
        if snapshot is None:
            return False, ["ERR ARG"]
        self.repo.load(snapshot)
        return True, ["OK ROLLBACK to=%d seq=%d" % (target, target)]

    def _report(self, pairs):
        mode, err = lexer.as_upper(pairs.get("mode"))
        if err is not None:
            return False, ["ERR ARG"]
        if mode == "STATE":
            if not lexer.check_keys(pairs, ("mode",)):
                return False, ["ERR ARG"]
            return True, metrics.render_state(self.repo, self.journal.seq)
        if mode == "COUNT":
            if not lexer.check_keys(pairs, ("mode",)):
                return False, ["ERR ARG"]
            return True, metrics.render_count(self.repo, self.journal.seq)
        if mode == "STATS":
            if not lexer.check_keys(pairs, ("mode",)):
                return False, ["ERR ARG"]
            return True, metrics.render_stats(self.repo)
        if mode == "BOARD":
            if not lexer.check_keys(pairs, ("mode", "k")):
                return False, ["ERR ARG"]
            return True, search.render_board(self.repo, pairs)
        if mode == "FILTER":
            if not lexer.check_keys(pairs, ("mode", "class", "min_gold", "limit", "sort")):
                return False, ["ERR ARG"]
            return True, search.render_filter(self.repo, pairs)
        return False, ["ERR ARG"]

    def _with_alert(self, hero, lines):
        """Threshold policy: flag heroes below 40% of their maximum HP."""
        if hero.hp * 10 < hero.maxhp * 4:
            lines.append("ALERT id=%d hp=%d max=%d" % (hero.hid, hero.hp, hero.maxhp))
        return lines
