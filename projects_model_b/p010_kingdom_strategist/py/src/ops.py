"""Stateful kingdom commands: economy, recruitment and deterministic battle."""
import domain
import lexer


class OperationEngine:
    """Mutating command handlers sharing a registry and journal."""

    def __init__(self, registry, journal):
        self.reg = registry
        self.journal = journal

    def found(self, args):
        missing = lexer.require(args, ("id", "name", "terrain", "grain", "gold", "troops"))
        if missing:
            return "ERR " + missing
        grain = lexer.nonnegative(args, "grain")
        gold = lexer.nonnegative(args, "gold")
        troops = lexer.positive(args, "troops")
        if grain is None or gold is None or troops is None:
            return "ERR SYNTAX"
        if args["terrain"] not in domain.TERRAIN:
            return "ERR TERRAIN"
        if not domain.valid_word(args["id"]):
            return "ERR ID"
        if not domain.valid_word(args["name"]):
            return "ERR NAME"
        if self.reg.has(args["id"]):
            return "ERR EXISTS"
        k = domain.make_kingdom(args["id"], args["name"], args["terrain"], grain, gold, troops)
        self.journal.record("FOUND", self.reg.snapshot())
        self.reg.add(k)
        return "FOUND id=%s terrain=%s status=%s" % (k.kid, k.terrain, k.status)

    def develop(self, args):
        missing = lexer.require(args, ("id", "sector", "amount"))
        if missing:
            return "ERR " + missing
        k = self.reg.get(args["id"])
        if k is None:
            return "ERR NOTFOUND"
        if args["sector"] not in domain.SECTORS:
            return "ERR SECTOR"
        amount = lexer.positive(args, "amount", 10)
        if amount is None:
            return "ERR SYNTAX"
        if k.status != domain.ACTIVE:
            return "ERR STATE"
        cost_gold, cost_grain = amount * 25, amount * 10
        if k.gold < cost_gold or k.grain < cost_grain:
            return "ERR RESOURCE"
        self.journal.record("DEVELOP", self.reg.snapshot())
        k.gold -= cost_gold
        k.grain -= cost_grain
        setattr(k, args["sector"], getattr(k, args["sector"]) + amount)
        return "DEVELOP id=%s sector=%s level=%d grain=%d gold=%d" % (
            k.kid, args["sector"], getattr(k, args["sector"]), k.grain, k.gold)

    def recruit(self, args):
        missing = lexer.require(args, ("id", "amount"))
        if missing:
            return "ERR " + missing
        k = self.reg.get(args["id"])
        if k is None:
            return "ERR NOTFOUND"
        amount = lexer.positive(args, "amount", 50)
        if amount is None:
            return "ERR SYNTAX"
        if k.status != domain.ACTIVE:
            return "ERR STATE"
        cost_gold, cost_grain = amount * 12, amount * 6
        if k.gold < cost_gold or k.grain < cost_grain:
            return "ERR RESOURCE"
        self.journal.record("RECRUIT", self.reg.snapshot())
        k.gold -= cost_gold
        k.grain -= cost_grain
        k.troops += amount
        return "RECRUIT id=%s troops=%d grain=%d gold=%d" % (k.kid, k.troops, k.grain, k.gold)

    def march(self, args):
        missing = lexer.require(args, ("attacker", "defender", "troops"))
        if missing:
            return "ERR " + missing
        sent = lexer.positive(args, "troops")
        if sent is None:
            return "ERR SYNTAX"
        attacker = self.reg.get(args["attacker"])
        defender = self.reg.get(args["defender"])
        if attacker is None or defender is None:
            return "ERR NOTFOUND"
        if attacker.kid == defender.kid:
            return "ERR BAD_TARGET"
        if attacker.status != domain.ACTIVE or defender.status != domain.ACTIVE:
            return "ERR STATE"
        if sent > attacker.troops:
            return "ERR TROOPS"
        if sent <= 0:
            return "ERR SYNTAX"
        self.journal.record("MARCH", self.reg.snapshot())
        atk_power = sent * (attacker.morale + attacker.barracks * 6
                            + domain.TERRAIN[attacker.terrain][0] * 10)
        def_power = defender.troops * (defender.morale + defender.walls * 8
                                       + domain.TERRAIN[defender.terrain][1] * 10)
        if atk_power > def_power:
            result = "WIN"
            defender_losses = min(defender.troops, sent // 2 + 8)
            attacker_losses = min(sent, defender.troops // 4 + 3)
            loot = min(defender.gold, defender_losses * 4 + 5)
            defender.gold -= loot
            attacker.gold += loot
            attacker.wins += 1
            defender.losses += 1
            attacker.morale = min(100, attacker.morale + 4)
            defender.morale = max(0, defender.morale - 6)
        else:
            result = "LOSS"
            loot = 0
            attacker_losses = min(sent, defender.troops // 3 + 6)
            defender_losses = min(defender.troops, sent // 4 + 2)
            attacker.losses += 1
            defender.wins += 1
            attacker.morale = max(0, attacker.morale - 8)
            defender.morale = min(100, defender.morale + 3)
        attacker.troops -= attacker_losses
        defender.troops -= defender_losses
        if attacker.troops == 0:
            attacker.status = domain.FALLEN
        if defender.troops == 0:
            defender.status = domain.FALLEN
        return ("BATTLE attacker=%s defender=%s result=%s attacker_losses=%d "
                "defender_losses=%d loot=%d attacker_troops=%d defender_troops=%d "
                "attacker_status=%s defender_status=%s") % (
            attacker.kid, defender.kid, result, attacker_losses, defender_losses,
            loot, attacker.troops, defender.troops, attacker.status, defender.status)
