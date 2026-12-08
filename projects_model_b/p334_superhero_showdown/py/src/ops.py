"""Stateful combat operations: roster, summon, strike and rollback."""

import domain
import lexer


def field_int(fields, key, low, high):
    """Decode one required bounded integer field as (value, error)."""
    raw, err = lexer.require(fields, key)
    if err is not None:
        return None, err
    return lexer.decode_range(raw, low, high)


class OperationEngine:
    """Applies policy checks, mutates the registry and feeds the journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def roster(self, fields):
        """Register a superhero after validating every supplied bound."""
        err = lexer.reject_unknown(fields, ("hid", "name", "power", "agility", "energy"))
        if err is not None:
            return ["ERR " + err]
        hid, err = lexer.require(fields, "hid")
        if err is not None:
            return ["ERR " + err]
        if not lexer.valid_id(hid):
            return ["ERR SYNTAX"]
        name, err = lexer.require(fields, "name")
        if err is not None:
            return ["ERR " + err]
        if not lexer.valid_id(name):
            return ["ERR SYNTAX"]
        power, err = field_int(fields, "power", domain.POWER_MIN, domain.POWER_MAX)
        if err is not None:
            return ["ERR " + err]
        agility, err = field_int(fields, "agility", domain.AGILITY_MIN, domain.AGILITY_MAX)
        if err is not None:
            return ["ERR " + err]
        energy, err = field_int(fields, "energy", domain.ENERGY_MIN, domain.ENERGY_MAX)
        if err is not None:
            return ["ERR " + err]
        if self.registry.hero(hid) is not None:
            return ["ERR DUP_ID"]
        if self.registry.hero_count() >= domain.MAX_HEROES:
            return ["ERR FULL"]
        hero = domain.build_hero(hid, name, power, agility, energy)
        if hero is None or not hero.invariant():
            return ["ERR RANGE"]
        self.registry.add_hero(hero)
        return ["OK ROSTER hid=%s energy=%d heroes=%d" % (hid, hero.energy, self.registry.hero_count())]

    def summon(self, fields):
        """Spawn a villain with an armor pool measured in basis points."""
        err = lexer.reject_unknown(fields, ("vid", "hp", "armor", "threat"))
        if err is not None:
            return ["ERR " + err]
        vid, err = lexer.require(fields, "vid")
        if err is not None:
            return ["ERR " + err]
        if not lexer.valid_id(vid):
            return ["ERR SYNTAX"]
        hp, err = field_int(fields, "hp", domain.HP_MIN, domain.HP_MAX)
        if err is not None:
            return ["ERR " + err]
        armor, err = field_int(fields, "armor", 0, domain.ARMOR_BPS_MAX)
        if err is not None:
            return ["ERR " + err]
        threat, err = field_int(fields, "threat", domain.THREAT_MIN, domain.THREAT_MAX)
        if err is not None:
            return ["ERR " + err]
        if self.registry.villain(vid) is not None:
            return ["ERR DUP_ID"]
        if self.registry.villain_count() >= domain.MAX_VILLAINS:
            return ["ERR FULL"]
        villain = domain.build_villain(vid, hp, armor, threat)
        if villain is None or not villain.invariant():
            return ["ERR RANGE"]
        self.registry.add_villain(villain)
        return ["OK SUMMON vid=%s hp=%d villains=%d" % (vid, villain.hp, self.registry.villain_count())]

    def strike(self, fields):
        """Resolve one combo strike, snapshotting state before mutation."""
        err = lexer.reject_unknown(fields, ("hid", "vid", "combo"))
        if err is not None:
            return ["ERR " + err]
        hid, err = lexer.require(fields, "hid")
        if err is not None:
            return ["ERR " + err]
        vid, err = lexer.require(fields, "vid")
        if err is not None:
            return ["ERR " + err]
        combo, err = field_int(fields, "combo", domain.COMBO_MIN, domain.COMBO_MAX)
        if err is not None:
            return ["ERR " + err]
        hero = self.registry.hero(hid)
        if hero is None:
            return ["ERR NO_HERO"]
        villain = self.registry.villain(vid)
        if villain is None:
            return ["ERR NO_VILLAIN"]
        if villain.defeated():
            return ["ERR DEFEATED"]
        cost = domain.combo_cost(combo)
        if hero.energy < cost:
            return ["ERR LOW_ENERGY"]
        if self.journal.full():
            return ["ERR FULL"]
        energy_before = hero.energy
        hp_before = villain.hp
        damage = domain.strike_damage(hero.power, hero.agility, combo, villain.armor, villain.hp)
        crit = 1 if combo >= domain.CRIT_COMBO else 0
        hero.energy = energy_before - cost
        hero.strikes += 1
        hero.total_damage += damage
        villain.hp = hp_before - damage
        villain.strikes += 1
        villain.total_damage += damage
        self.journal.record(hid, vid, energy_before, hp_before, damage)
        return ["OK STRIKE hid=%s vid=%s damage=%d hp=%d crit=%d defeated=%d"
                % (hid, vid, damage, villain.hp, crit, 1 if villain.defeated() else 0)]

    def rollback(self, fields):
        """Replay history backwards, restoring energy and hp snapshots."""
        err = lexer.reject_unknown(fields, ("n",))
        if err is not None:
            return ["ERR " + err]
        count, err = field_int(fields, "n", 1, domain.TOPK_MAX)
        if err is not None:
            return ["ERR " + err]
        undone = self.journal.rollback(count, self.registry)
        if undone is None:
            return ["ERR NO_HISTORY"]
        return ["OK ROLLBACK n=%d remaining=%d" % (count, self.journal.size())]
