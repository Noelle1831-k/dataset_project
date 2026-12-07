"""Stateful realm operations, policies, and command responses."""

import domain
import lexer


class OperationEngine:
    """Applies all mutating commands against a registry and journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _commit(self):
        """Record the freshly mutated repository at the next revision."""
        step = self.journal.current_step() + 1
        self.journal.record(step, self.registry)
        return step

    def init_realm(self, args):
        """Create an active capital after exact argument validation."""
        allowed = {"realm", "gold", "food", "troops", "terrain"}
        if not lexer.accepts(args, allowed, allowed):
            return "ERR BAD_ARGS"
        name = lexer.parse_name(args["realm"])
        gold = lexer.parse_int(args["gold"])
        food = lexer.parse_int(args["food"])
        garrison = lexer.parse_int(args["troops"])
        terrain = lexer.parse_terrain(args["terrain"])
        if None in (name, gold, food, garrison, terrain):
            return "ERR BAD_ARGS"
        if self.registry.find_realm(name) is not None:
            return "ERR DUP_REALM"
        if len(self.registry.realms) >= domain.MAX_REALMS:
            return "ERR LIMIT"
        realm = domain.build_realm(name, gold, food, garrison, terrain)
        self.registry.add_realm(realm)
        step = self._commit()
        return "OK INIT realm=%s step=%d" % (name, step)

    def recruit(self, args):
        """Recruit one bounded army and deduct its integer resource cost."""
        allowed = {"realm", "army", "troops", "terrain"}
        if not lexer.accepts(args, allowed, allowed):
            return "ERR BAD_ARGS"
        name = lexer.parse_name(args["realm"])
        ident = lexer.parse_name(args["army"])
        troops = lexer.parse_int(args["troops"])
        terrain = lexer.parse_terrain(args["terrain"])
        if None in (name, ident, troops, terrain):
            return "ERR BAD_ARGS"
        if troops < 1 or troops > domain.MAX_RECRUIT:
            return "ERR BAD_ARGS"
        realm = self.registry.find_realm(name)
        if realm is None:
            return "ERR NOT_FOUND"
        if realm.status != domain.ACTIVE:
            return "ERR INACTIVE"
        if self.registry.find_army(ident) is not None:
            return "ERR DUP_ARMY"
        if self.registry.count_realm_armies(name) >= domain.MAX_ARMIES_PER_REALM:
            return "ERR LIMIT"
        cost_gold = troops * 2
        cost_food = troops
        if realm.gold < cost_gold or realm.food < cost_food:
            return "ERR RESOURCE"
        realm.gold -= cost_gold
        realm.food -= cost_food
        army = domain.build_army(ident, name, troops, terrain)
        self.registry.add_army(army)
        step = self._commit()
        return ("OK RECRUIT army=%s realm=%s troops=%d cost_gold=%d "
                "cost_food=%d step=%d" %
                (ident, name, troops, cost_gold, cost_food, step))

    def march(self, args):
        """Resolve one deterministic terrain battle and apply its effects."""
        allowed = {"army", "target"}
        if not lexer.accepts(args, allowed, allowed):
            return "ERR BAD_ARGS"
        ident = lexer.parse_name(args["army"])
        target_name = lexer.parse_name(args["target"])
        if ident is None or target_name is None:
            return "ERR BAD_ARGS"
        army = self.registry.find_army(ident)
        target = self.registry.find_realm(target_name)
        if army is None or target is None:
            return "ERR NOT_FOUND"
        if army.status == domain.DESTROYED:
            return "ERR DESTROYED"
        attacker = self.registry.find_realm(army.realm)
        if attacker is None or attacker.status != domain.ACTIVE:
            return "ERR INACTIVE"
        if target_name == army.realm:
            return "ERR OWN_TARGET"
        if target.status != domain.ACTIVE:
            return "ERR CONQUERED"
        battle = domain.resolve_battle(army, target)
        army.troops = battle.survivors
        if battle.survivors == 0:
            army.status = domain.DESTROYED
        if battle.victory:
            attacker.conquered += 1
            attacker.gold += battle.loot_gold
            attacker.food += battle.loot_food
            target.gold -= battle.loot_gold
            target.food -= battle.loot_food
            target.garrison = 0
            target.status = domain.CONQUERED
        else:
            target.garrison -= battle.defender_losses
        step = self._commit()
        result = "VICTORY" if battle.victory else "DEFEAT"
        return ("OK MARCH army=%s result=%s attack=%d defense=%d losses=%d "
                "survivors=%d target=%s step=%d" %
                (ident, result, battle.attack, battle.defence, battle.losses,
                 battle.survivors, target_name, step))

    def rollback(self, args):
        """Restore a committed revision and drop every later snapshot."""
        allowed = {"step"}
        if not lexer.accepts(args, allowed, allowed):
            return "ERR BAD_ARGS"
        target = lexer.parse_int(args["step"])
        if target is None:
            return "ERR BAD_ARGS"
        if target > self.journal.current_step():
            return "ERR STEP_RANGE"
        state = self.journal.restore(target)
        if state is None:
            return "ERR STEP_RANGE"
        self.registry.restore(state)
        return ("OK ROLLBACK step=%d realms=%d armies=%d" %
                (target, len(self.registry.realms), len(self.registry.armies)))
