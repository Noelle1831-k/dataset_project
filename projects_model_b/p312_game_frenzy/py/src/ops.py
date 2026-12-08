"""Stateful arena commands, policy checks and transactional mutations."""
from domain import apply_gear, build_player, strike_damage
from lexer import check_keys, parse_int, valid_id


class OperationEngine:
    """Coordinates registry mutations with the rollback journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _frame(self):
        self.journal.push(self.registry.snapshot())

    def init(self, args):
        error = check_keys(args, [], [])
        if error:
            return None, error
        self.registry.reset()
        self.journal.clear()
        return "OK INIT", None

    def register(self, args):
        error = check_keys(args, ["id", "role"], ["id", "role"])
        if error:
            return None, error
        pid = args["id"]
        if not valid_id(pid):
            return None, "BAD_ID"
        role = args["role"].upper()
        player, error = build_player(pid, role)
        if error:
            return None, error
        if self.registry.find(pid) is not None:
            return None, "DUP_ID"
        self._frame()
        self.registry.add(player)
        return ("OK REGISTER id=%s role=%s hp=%d atk=%d def=%d"
                % (pid, role, player.hp, player.atk, player.defn)), None

    def equip(self, args):
        error = check_keys(args, ["id", "item"], ["id", "item"])
        if error:
            return None, error
        pid = args["id"]
        if not valid_id(pid):
            return None, "BAD_ID"
        player = self.registry.find(pid)
        if player is None:
            return None, "NO_PLAYER"
        item = args["item"].upper()
        self._frame()
        error = apply_gear(player, item)
        if error:
            self.journal.frames.pop()
            return None, error
        return ("OK EQUIP id=%s item=%s atk=%d def=%d hp=%d max=%d"
                % (pid, item, player.atk, player.defn, player.hp,
                   player.max_hp)), None

    def strike(self, args):
        error = check_keys(args, ["attacker", "target"],
                           ["attacker", "target"])
        if error:
            return None, error
        attacker_id = args["attacker"]
        target_id = args["target"]
        if not valid_id(attacker_id) or not valid_id(target_id):
            return None, "BAD_ID"
        if attacker_id == target_id:
            return None, "SELF_TARGET"
        attacker = self.registry.find(attacker_id)
        if attacker is None:
            return None, "NO_ACTOR"
        target = self.registry.find(target_id)
        if target is None:
            return None, "NO_TARGET"
        if not attacker.alive() or not target.alive():
            return None, "KO"
        self._frame()
        damage = strike_damage(attacker, target)
        target.hp -= damage
        if target.hp < 0:
            target.hp = 0
        attacker.score += damage
        knockout = 0
        if not target.alive():
            knockout = 1
            attacker.score += 100
            attacker.kos += 1
            attacker.wins += 1
            target.losses += 1
        self.registry.tick += 1
        return ("OK STRIKE tick=%d atk=%s tgt=%s dmg=%d hp=%d ko=%d score=%d"
                % (self.registry.tick, attacker_id, target_id, damage,
                   target.hp, knockout, attacker.score)), None

    def step(self, args):
        error = check_keys(args, ["n"], ["n"])
        if error:
            return None, error
        amount, error = parse_int(args["n"], 1, 50)
        if error:
            return None, error
        self._frame()
        self.registry.tick += amount
        healed = 0
        for player in self.registry.ordered():
            if not player.alive():
                continue
            old_hp = player.hp
            player.hp = min(player.max_hp, player.hp + amount * 2)
            healed += player.hp - old_hp
        return ("OK STEP n=%d tick=%d healed=%d alive=%d"
                % (amount, self.registry.tick, healed,
                   self.registry.alive_count())), None

    def rollback(self, args):
        error = check_keys(args, ["n"], ["n"])
        if error:
            return None, error
        depth, error = parse_int(args["n"], 1, 1000000)
        if error:
            return None, error
        snapshot, error = self.journal.undo(depth)
        if error:
            return None, error
        self.registry.restore(snapshot)
        return ("OK ROLLBACK n=%d tick=%d players=%d"
                % (depth, self.registry.tick, self.registry.count())), None
