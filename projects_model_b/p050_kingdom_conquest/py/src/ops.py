"""Stateful command operations: economy, warfare and tick resolution."""

import domain
from lexer import ParseError, parse_int, parse_word


def _only_keys(args, allowed):
    for key in args:
        if key not in allowed:
            raise ParseError("ARG")


def _int_arg(args, key, default):
    if key not in args:
        if default is None:
            raise ParseError("ARG")
        return default
    return parse_int(args[key])


class OperationEngine:
    """Executes validated mutations against a Repository, journalling first."""

    def __init__(self, repo, journal):
        self.repo = repo
        self.journal = journal

    def init(self, args):
        _only_keys(args, ("gold", "food", "wood", "pop", "land"))
        if self.repo.initialized():
            raise ParseError("CONFLICT")
        gold = _int_arg(args, "gold", 600)
        food = _int_arg(args, "food", 400)
        wood = _int_arg(args, "wood", 300)
        pop = _int_arg(args, "pop", 120)
        land = _int_arg(args, "land", 6)
        for value in (gold, food, wood):
            if value < 0 or value > domain.RESOURCE_MAX:
                raise ParseError("RANGE")
        if pop < 0 or pop > 100000 or land < 1 or land > 100:
            raise ParseError("RANGE")
        self.journal.record("INIT", self.repo.state)
        self.repo.start(gold, food, wood, pop, land)
        return [
            "OK INIT turn=1 gold=%d food=%d wood=%d pop=%d land=%d cap=%d"
            % (gold, food, wood, pop, land, self.repo.capacity())
        ]

    def develop(self, args):
        _only_keys(args, ("kind", "n"))
        if "kind" not in args:
            raise ParseError("ARG")
        kind = parse_word(args["kind"])
        if kind not in domain.DEVELOP_KINDS:
            raise ParseError("ARG")
        count = _int_arg(args, "n", 1)
        if count < 1 or count > 500:
            raise ParseError("RANGE")
        state = self.repo.state
        if kind in domain.BUILDING_COSTS:
            gold, wood, _ = domain.BUILDING_COSTS[kind]
            if state.gold < gold * count or state.wood < wood * count:
                raise ParseError("RESOURCE")
            self.journal.record("DEVELOP", state)
            state.gold -= gold * count
            state.wood -= wood * count
            field = domain.BUILDING_FIELD[kind]
            setattr(state, field, getattr(state, field) + count)
        else:
            gold, food = domain.UNIT_COSTS[kind]
            if state.gold < gold * count or state.food < food * count:
                raise ParseError("RESOURCE")
            if self.repo.troops() + count > self.repo.capacity():
                raise ParseError("RANGE")
            self.journal.record("DEVELOP", state)
            state.gold -= gold * count
            state.food -= food * count
            field = domain.UNIT_FIELD[kind]
            setattr(state, field, getattr(state, field) + count)
        self.repo.bump("develops")
        return [
            "OK DEVELOP kind=%s n=%d gold=%d food=%d wood=%d troops=%d cap=%d"
            % (kind, count, state.gold, state.food, state.wood,
               self.repo.troops(), self.repo.capacity())
        ]

    def march(self, args):
        _only_keys(args, ("target", "inf", "arc", "cav"))
        target = _int_arg(args, "target", None)
        if target < 1 or target > 8:
            raise ParseError("NOT_FOUND")
        if self.repo.owns(target):
            raise ParseError("CONFLICT")
        inf = _int_arg(args, "inf", 0)
        arc = _int_arg(args, "arc", 0)
        cav = _int_arg(args, "cav", 0)
        state = self.repo.state
        if inf < 0 or arc < 0 or cav < 0:
            raise ParseError("RANGE")
        if inf > state.inf or arc > state.arc or cav > state.cav:
            raise ParseError("RANGE")
        sent = inf + arc + cav
        if sent == 0:
            raise ParseError("ARG")
        row = domain.province(target)
        power = 3 * inf + 5 * arc + 8 * cav
        defense = row[2]
        self.journal.record("MARCH", state)
        state.marches += 1
        if power >= defense:
            losses = (defense * sent) // (power + defense)
            survivors = sent - losses
            remaining = losses
            for amount, field in ((inf, "inf"), (arc, "arc"), (cav, "cav")):
                take = amount if amount < remaining else remaining
                remaining -= take
                setattr(state, field, getattr(state, field) - take)
            state.gold += row[4]
            self.repo.annex(target)
            state.wins += 1
            result = "win"
        else:
            losses = sent
            survivors = 0
            state.inf -= inf
            state.arc -= arc
            state.cav -= cav
            state.losses += 1
            result = "loss"
        return [
            "OK MARCH target=%d result=%s power=%d def=%d losses=%d survivors=%d loot=%d owned=%d"
            % (target, result, power, defense, losses, survivors,
               row[4] if result == "win" else 0, len(state.owned))
        ]

    def step(self, args):
        _only_keys(args, ("n",))
        ticks = _int_arg(args, "n", 1)
        if ticks < 1 or ticks > 50:
            raise ParseError("RANGE")
        state = self.repo.state
        self.journal.record("STEP", state)
        state.steps += 1
        for _ in range(ticks):
            self._tick()
        return [
            "OK STEP turn=%d gold=%d food=%d wood=%d pop=%d troops=%d"
            % (state.turn, state.gold, state.food, state.wood, state.pop,
               self.repo.troops())
        ]

    def _tick(self):
        state = self.repo.state
        state.gold += state.market * 18
        state.food += state.farm * 30
        state.wood += state.lumber * 25
        state.food -= state.pop // 10 + self.repo.troops() // 2
        state.gold -= self.repo.troops() // 4
        if state.food < 0:
            state.food = 0
            state.pop -= state.pop // 20
        else:
            state.pop += state.land * 3 + 1
            if state.pop > state.land * 40:
                state.pop = state.land * 40
        if state.gold < 0:
            state.gold = 0
        state.turn += 1

    def undo(self, args):
        _only_keys(args, ())
        entry = self.journal.rollback()
        if entry is None:
            raise ParseError("EMPTY")
        op, snapshot = entry
        self.repo.state = self.journal.restore(snapshot)
        state = self.repo.state
        return [
            "OK UNDO op=%s turn=%d gold=%d food=%d wood=%d"
            % (op, state.turn, state.gold, state.food, state.wood)
        ]
