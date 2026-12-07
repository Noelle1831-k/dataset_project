"""Stateful arena operations, policy rules and kill rewards."""
from domain import (AMMO_CAP, ARMOR_CAP, HP_CAP, SUPPLY_PRICES, WEAPONS,
                    build_enemy, build_player, current_wave, supply_target)
from journal import JournalLog
from lexer import check_keys, parse_choice, parse_ident, parse_int
from registry import Registry


class OperationEngine:
    """Owns player, registry, score and journal for one run."""

    def __init__(self):
        self.initialized = False
        self.player = None
        self.registry = Registry()
        self.journal = JournalLog()
        self.score = 0
        self.kills = 0
        self.tick = 0

    def _snapshot(self):
        """Capture detached-looking state; the journal clones it."""
        return {"player": self.player, "enemies": self.registry.snapshot(),
                "score": self.score, "kills": self.kills, "tick": self.tick}

    def _restore(self, state):
        """Rehydrate all state from a journal snapshot."""
        self.player = state["player"]
        self.registry.restore(state["enemies"])
        self.score = state["score"]
        self.kills = state["kills"]
        self.tick = state["tick"]

    def _record(self):
        """Save a checkpoint after every successful mutation."""
        return self.journal.record(self._snapshot())

    def _init(self, tokens):
        if self.initialized:
            return False, ["ERR STATE"]
        err = check_keys(tokens, ("hp", "ammo", "armor", "sector", "wave"))
        if err:
            return False, ["ERR " + err]
        values = {}
        bounds = {"hp": (1, HP_CAP), "ammo": (0, AMMO_CAP),
                  "armor": (0, ARMOR_CAP), "sector": (0, 9), "wave": (1, 9)}
        for key, limits in bounds.items():
            values[key], err = parse_int(tokens[key], *limits)
            if err:
                return False, ["ERR " + err]
        self.player = build_player(values["hp"], values["ammo"],
                                   values["armor"], values["sector"],
                                   values["wave"])
        self.registry = Registry()
        self.journal = JournalLog()
        self.score = 0
        self.kills = 0
        self.tick = 0
        self.initialized = True
        self._record()
        return True, ["OK INIT hp=%d ammo=%d armor=%d sector=%d wave=%d"
                      % (self.player.hp, self.player.ammo, self.player.armor,
                         self.player.sector, self.player.base_wave)]

    def _spawn(self, tokens):
        err = check_keys(tokens, ("id", "kind", "hp", "threat", "sector"))
        if err:
            return False, ["ERR " + err]
        ident, err = parse_ident(tokens["id"])
        if err:
            return False, ["ERR " + err]
        kind, err = parse_choice(tokens["kind"], ("grunt", "brute", "stalker"))
        if err:
            return False, ["ERR " + err]
        hp, err = parse_int(tokens["hp"], 1, HP_CAP)
        threat, err2 = parse_int(tokens["threat"], 1, 20)
        sector, err3 = parse_int(tokens["sector"], 0, 9)
        if err or err2 or err3:
            return False, ["ERR BAD_ARG"]
        self.tick += 1
        enemy = build_enemy(ident, kind, hp, threat, sector, self.tick)
        code = self.registry.add(enemy)
        if code:
            self.tick -= 1
            return False, ["ERR " + code]
        self._record()
        return True, ["OK SPAWN id=%s kind=%s hp=%d threat=%d sector=%d active=%d"
                      % (ident, kind, hp, threat, sector,
                         self.registry.active_count())]

    def _engage(self, tokens):
        err = check_keys(tokens, ("id", "weapon", "power"))
        if err:
            return False, ["ERR " + err]
        ident, err = parse_ident(tokens["id"])
        weapon, err2 = parse_choice(tokens["weapon"], tuple(WEAPONS))
        power, err3 = parse_int(tokens["power"], 1, 9)
        if err or err2 or err3:
            return False, ["ERR BAD_ARG"]
        enemy = self.registry.get(ident)
        if enemy is None:
            return False, ["ERR NOT_FOUND"]
        if not self.player.alive():
            return False, ["ERR STATE"]
        if not enemy.active:
            return False, ["ERR INACTIVE"]
        spec = WEAPONS[weapon]
        if abs(self.player.sector - enemy.sector) > spec.reach:
            return False, ["ERR RANGE"]
        if self.player.ammo < spec.cost:
            return False, ["ERR AMMO"]
        self.player.ammo -= spec.cost
        damage = power * spec.multiplier
        enemy.hp = max(0, enemy.hp - damage)
        killed = enemy.hp <= 0
        retaliation = 0
        if killed:
            enemy.active = False
            self.kills += 1
            wave = current_wave(self.player, self.kills)
            gain = (20 + 2 * enemy.max_hp + 3 * enemy.threat
                    + 4 * power) * wave
            self.score += gain
        else:
            raw = enemy.threat * 2
            retaliation = max(0, raw - self.player.armor // 10)
            self.player.hp = max(0, self.player.hp - retaliation)
            if raw > 0:
                self.player.armor = max(0, self.player.armor - 1)
            wave = current_wave(self.player, self.kills)
        self.tick += 1
        self._record()
        return True, ["OK ENGAGE id=%s damage=%d killed=%d hp_left=%d score=%d hp=%d ammo=%d wave=%d retaliation=%d"
                      % (ident, damage, 1 if killed else 0, enemy.hp,
                         self.score, self.player.hp, self.player.ammo, wave,
                         retaliation)]

    def _supply(self, tokens):
        err = check_keys(tokens, ("kind", "amount"))
        if err:
            return False, ["ERR " + err]
        kind, err = parse_choice(tokens["kind"], tuple(SUPPLY_PRICES))
        amount, err2 = parse_int(tokens["amount"], 1, 50)
        if err or err2:
            return False, ["ERR BAD_ARG"]
        if not self.player.alive():
            return False, ["ERR STATE"]
        field, cap = supply_target(self.player, kind)
        if getattr(self.player, field) + amount > cap:
            return False, ["ERR CAP"]
        cost = SUPPLY_PRICES[kind] * amount
        if self.score < cost:
            return False, ["ERR SCORE"]
        self.score -= cost
        setattr(self.player, field, getattr(self.player, field) + amount)
        self.tick += 1
        self._record()
        return True, ["OK SUPPLY kind=%s amount=%d hp=%d ammo=%d armor=%d score=%d"
                      % (kind, amount, self.player.hp, self.player.ammo,
                         self.player.armor, self.score)]

    def _rollback(self, tokens):
        err = check_keys(tokens, ("steps",))
        if err:
            return False, ["ERR " + err]
        steps, err = parse_int(tokens["steps"], 1, 10)
        if err:
            return False, ["ERR " + err]
        state = self.journal.rollback(steps)
        if state is None:
            return False, ["ERR RANGE"]
        self._restore(state)
        return True, ["OK ROLLBACK steps=%d tick=%d score=%d hp=%d kills=%d"
                      % (steps, self.tick, self.score, self.player.hp,
                         self.kills)]

    def _report(self, tokens):
        from metrics import render_summary, render_state
        from search import build_filter
        mode = tokens.get("mode")
        if mode == "state":
            if check_keys(tokens, ("mode",)):
                return False, ["ERR BAD_ARG"]
            return True, [render_state(self.player, self.score, self.kills,
                                       current_wave(self.player, self.kills),
                                       self.tick, self.registry)]
        if mode == "summary":
            if check_keys(tokens, ("mode",)):
                return False, ["ERR BAD_ARG"]
            return True, render_summary(self.player, self.registry,
                                        self.score, self.kills, self.tick)
        if mode == "filter":
            lines, err = build_filter(self.registry, tokens)
            return (err is None), lines if err is None else ["ERR " + err]
        return False, ["ERR BAD_ARG"]

    def handle(self, command, tokens):
        """Route one tokenized command through initialization guards."""
        if command == "INIT":
            return self._init(tokens)
        if not self.initialized:
            return False, ["ERR NOT_INIT"]
        if command == "SPAWN":
            return self._spawn(tokens)
        if command == "ENGAGE":
            return self._engage(tokens)
        if command == "SUPPLY":
            return self._supply(tokens)
        if command == "ROLLBACK":
            return self._rollback(tokens)
        if command == "REPORT":
            return self._report(tokens)
        return False, ["ERR UNKNOWN_CMD"]
