"""Stateful kingdom operations: economy, diplomacy, warfare and rollback."""

from domain import (
    MAX_ARMY,
    MAX_LEVEL,
    MAX_POP,
    MAX_TREATIES,
    MAX_TURNS,
    RESOURCE_CAP,
    STANCE_ALLY,
    STANCE_INDEX,
    STANCE_NEUTRAL,
    STANCE_WAR,
    STRUCTURE_INDEX,
    Kingdom,
    ally_count,
    build_cost,
    clamp,
    faction_hash,
    kind_name,
    stance_name,
    upgrade_cost,
)
from journal import JournalLog
from lexer import int_arg, word_arg
from metrics import format_state
from registry import Repository


class OperationEngine:
    """Applies validated commands to the realm and journals every mutation."""

    def __init__(self):
        self.realm = Kingdom()
        self.journal = JournalLog()

    def _fail(self, code):
        """Emit an error record and return the status code."""
        print("ERR " + code)
        return code

    def _repository(self):
        """Repository for an initialized realm, or None with an error emitted."""
        if not self.realm.initialized:
            self._fail("NO_KINGDOM")
            return None
        return Repository(self.realm)

    def _emit(self, line):
        """Print a success record followed by the canonical state suffix."""
        print(line + " " + format_state(self.realm))

    def init(self, pairs):
        """Establish a fresh kingdom exactly once."""
        allowed = {"gold", "food", "wood", "stone", "pop", "army"}
        if set(pairs) - allowed or len(pairs) < 4:
            return self._fail("BAD_ARG")
        if self.realm.initialized:
            return self._fail("ALREADY_INIT")
        gold, err = int_arg(pairs, "gold")
        if err:
            return self._fail(err)
        food, err = int_arg(pairs, "food")
        if err:
            return self._fail(err)
        wood, err = int_arg(pairs, "wood")
        if err:
            return self._fail(err)
        stone, err = int_arg(pairs, "stone")
        if err:
            return self._fail(err)
        pop, err = int_arg(pairs, "pop", default=10, required=False)
        if err:
            return self._fail(err)
        army, err = int_arg(pairs, "army", default=0, required=False)
        if err:
            return self._fail(err)
        for value in (gold, food, wood, stone):
            if value < 0 or value > RESOURCE_CAP:
                return self._fail("BAD_VALUE")
        if pop < 1 or pop > MAX_POP or army < 0 or army > MAX_ARMY:
            return self._fail("BAD_VALUE")
        realm = self.realm
        realm.initialized = True
        realm.gold, realm.food, realm.wood, realm.stone = gold, food, wood, stone
        realm.pop, realm.army = pop, army
        realm.turn = 0
        self._emit("INIT ok=1")
        return "OK"

    def build(self, pairs):
        """Spend resources and append a level-1 structure."""
        if set(pairs) != {"type"}:
            return self._fail("BAD_ARG")
        repo = self._repository()
        if repo is None:
            return "NO_KINGDOM"
        kind = STRUCTURE_INDEX.get(pairs["type"])
        if kind is None:
            return self._fail("BAD_TYPE")
        if repo.full():
            return self._fail("MAX_STRUCTURES")
        cost = build_cost(kind)
        if not repo.affordable(cost):
            return self._fail("NO_RESOURCES")
        self.journal.record(self.realm)
        repo.pay(cost)
        item = repo.add(kind)
        self._emit(
            "BUILD ok=1 id=%d type=%s level=1 cost_gold=%d cost_wood=%d cost_stone=%d"
            % (item.sid, kind_name(kind), cost[0], cost[1], cost[2])
        )
        return "OK"

    def upgrade(self, pairs):
        """Raise an existing structure one level, capped at MAX_LEVEL."""
        if set(pairs) != {"id"}:
            return self._fail("BAD_ARG")
        repo = self._repository()
        if repo is None:
            return "NO_KINGDOM"
        sid, err = int_arg(pairs, "id")
        if err:
            return self._fail(err)
        item = repo.find(sid)
        if item is None:
            return self._fail("NOT_FOUND")
        if item.level >= MAX_LEVEL:
            return self._fail("MAX_LEVEL")
        cost = upgrade_cost(item.kind, item.level)
        if not repo.affordable(cost):
            return self._fail("NO_RESOURCES")
        self.journal.record(self.realm)
        repo.pay(cost)
        item.level += 1
        self._emit(
            "UPGRADE ok=1 id=%d type=%s level=%d cost_gold=%d cost_wood=%d cost_stone=%d"
            % (item.sid, kind_name(item.kind), item.level, cost[0], cost[1], cost[2])
        )
        return "OK"

    def _advance_one(self, realm):
        """Advance the economy by a single deterministic turn."""
        repo = Repository(realm)
        farms = repo.level_sum(1)
        markets = repo.level_sum(2)
        castles = repo.level_sum(0)
        barracks = repo.level_sum(3)
        allies = ally_count(realm.treaties)
        realm.turn += 1
        realm.gold = clamp(realm.gold + 5 + 8 * markets + 2 * allies, 0, RESOURCE_CAP)
        realm.food = clamp(realm.food + 4 + 6 * farms, 0, RESOURCE_CAP)
        realm.wood = clamp(realm.wood + 2 + 2 * farms, 0, RESOURCE_CAP)
        realm.stone = clamp(realm.stone + 1 + castles, 0, RESOURCE_CAP)
        realm.army = clamp(realm.army + 4 * barracks, 0, MAX_ARMY)
        balance = realm.food - realm.pop // 3
        if balance < 0:
            realm.food = 0
            realm.pop = clamp(realm.pop - 2, 1, MAX_POP)
            realm.famines += 1
        else:
            realm.food = clamp(balance, 0, RESOURCE_CAP)
            if balance >= 20:
                realm.pop = clamp(realm.pop + 1, 1, MAX_POP)

    def tick(self, pairs):
        """Advance a bounded number of turns, producing and consuming."""
        if set(pairs) != {"turns"}:
            return self._fail("BAD_ARG")
        if self._repository() is None:
            return "NO_KINGDOM"
        turns, err = int_arg(pairs, "turns")
        if err:
            return self._fail(err)
        if turns < 1 or turns > MAX_TURNS:
            return self._fail("BAD_VALUE")
        self.journal.record(self.realm)
        for _ in range(turns):
            self._advance_one(self.realm)
        self._emit("TICK ok=1 turns=%d famine_total=%d" % (turns, self.realm.famines))
        return "OK"

    def diplomacy(self, pairs):
        """Record or replace a faction stance."""
        if set(pairs) != {"faction", "stance"}:
            return self._fail("BAD_ARG")
        if self._repository() is None:
            return "NO_KINGDOM"
        faction, err = word_arg(pairs, "faction")
        if err:
            return self._fail(err)
        stance = STANCE_INDEX.get(pairs["stance"])
        if stance is None:
            return self._fail("BAD_STANCE")
        current = self.realm.treaties.get(faction)
        if current == stance:
            return self._fail("DUPLICATE")
        if current is None and len(self.realm.treaties) >= MAX_TREATIES:
            return self._fail("MAX_TREATIES")
        self.journal.record(self.realm)
        self.realm.treaties[faction] = stance
        self._emit(
            "DIPLOMACY ok=1 faction=%s stance=%s treaties=%d allies=%d"
            % (faction, stance_name(stance), len(self.realm.treaties), ally_count(self.realm.treaties))
        )
        return "OK"

    def march(self, pairs):
        """Resolve one deterministic campaign against a faction."""
        if set(pairs) != {"faction", "troops"}:
            return self._fail("BAD_ARG")
        repo = self._repository()
        if repo is None:
            return "NO_KINGDOM"
        faction, err = word_arg(pairs, "faction")
        if err:
            return self._fail(err)
        troops, err = int_arg(pairs, "troops")
        if err:
            return self._fail(err)
        if troops < 1 or troops > MAX_ARMY:
            return self._fail("BAD_VALUE")
        stance = self.realm.treaties.get(faction, STANCE_NEUTRAL)
        if stance == STANCE_ALLY:
            return self._fail("ALLIED")
        if self.realm.army < troops:
            return self._fail("NO_ARMY")
        self.journal.record(self.realm)
        foe = 40 + faction_hash(faction) % 60
        if stance == STANCE_WAR:
            foe -= 15
        else:
            foe += 10
        power = troops * 2 + repo.kingdom.defense()
        self.realm.army -= troops
        if power >= foe:
            loot = 10 + troops // 5
            self.realm.gold = clamp(self.realm.gold + loot, 0, RESOURCE_CAP)
            self.realm.wins += 1
            result = "win"
        else:
            loot = 0
            self.realm.army = clamp(self.realm.army - troops // 2, 0, MAX_ARMY)
            self.realm.gold = clamp(self.realm.gold - 25, 0, RESOURCE_CAP)
            self.realm.losses += 1
            result = "loss"
        self._emit(
            "MARCH ok=1 faction=%s result=%s power=%d foe=%d troops=%d loot=%d wins=%d losses=%d"
            % (faction, result, power, foe, troops, loot, self.realm.wins, self.realm.losses)
        )
        return "OK"

    def rollback(self, pairs):
        """Restore the snapshot taken before the last `steps` mutations."""
        if set(pairs) != {"steps"}:
            return self._fail("BAD_ARG")
        if self._repository() is None:
            return "NO_KINGDOM"
        steps, err = int_arg(pairs, "steps")
        if err:
            return self._fail(err)
        if steps < 1 or steps > 64:
            return self._fail("BAD_VALUE")
        restored = self.journal.restore(steps)
        if restored is None:
            return self._fail("NO_HISTORY")
        self.realm = restored
        self._emit("ROLLBACK ok=1 steps=%d restored=%d" % (steps, steps))
        return "OK"
