"""Stateful match operations, combat policy, and storm thresholds."""
from domain import DomainError, Player, WEAPONS, build_player
from journal import Journal
from registry import Registry
from lexer import decode_int, decode_text, ensure_args
import metrics
import search


class BattleEngine:
    """Mutable arena state for one deterministic match."""

    def __init__(self):
        self.registry = Registry()
        self.journal = Journal()
        self.tick = 0
        self.size = 100
        self.radius = 100
        self.initialized = False

    def snapshot(self):
        return {"tick": self.tick, "size": self.size, "radius": self.radius,
                "players": [player.snapshot() for player in self.registry.all_sorted()]}

    def restore(self, state):
        self.tick = state["tick"]
        self.size = state["size"]
        self.radius = state["radius"]
        self.registry.replace([Player.restore(row) for row in state["players"]])
        self.initialized = True

    def require_player(self, pid):
        player = self.registry.get(pid)
        if player is None:
            raise DomainError("NOTFOUND")
        return player

    def init_match(self, args):
        ensure_args(args, {"size", "zone"})
        size = decode_int(args, "size", 100)
        zone = decode_int(args, "zone", size)
        if not 50 <= size <= 1000 or not 1 <= zone <= size:
            raise DomainError("ARG")
        self.registry.clear()
        self.journal.clear()
        self.tick = 0
        self.size = size
        self.radius = zone
        self.initialized = True
        return "OK INIT size=%d zone=%d tick=0" % (size, zone)

    def register(self, args):
        ensure_args(args, {"id", "hp", "armor", "weapon", "team", "x", "y", "kits"})
        if not self.initialized:
            raise DomainError("STATE")
        player = build_player(args, self.size, decode_int, decode_text)
        if self.registry.get(player.id) is not None:
            raise DomainError("DUP")
        self.journal.record(self.snapshot())
        self.registry.add(player)
        return "OK REGISTER id=%s hp=%d armor=%d weapon=%s team=%s x=%d y=%d" % (
            player.id, player.hp, player.armor, player.weapon, player.team,
            player.x, player.y)

    def act(self, args):
        ensure_args(args, {"id", "action", "dx", "dy", "target"})
        if not self.initialized:
            raise DomainError("STATE")
        pid = decode_text(args, "id", required=True)
        player = self.require_player(pid)
        if player.hp <= 0:
            raise DomainError("DEAD")
        action = decode_text(args, "action", required=True)
        if action == "move":
            return self._move(player, args)
        if action == "attack":
            return self._attack(player, args)
        if action == "heal":
            return self._heal(player, args)
        if action == "retire":
            return self._retire(player, args)
        raise DomainError("ARG")

    def _move(self, player, args):
        ensure_args(args, {"id", "action", "dx", "dy"})
        dx = decode_int(args, "dx", 0)
        dy = decode_int(args, "dy", 0)
        nx, ny = player.x + dx, player.y + dy
        if dx == 0 and dy == 0:
            raise DomainError("ARG")
        if abs(nx) > self.size or abs(ny) > self.size:
            raise DomainError("RANGE")
        self.journal.record(self.snapshot())
        player.x, player.y = nx, ny
        self.tick += 1
        return "OK ACT id=%s action=move x=%d y=%d dist=%d tick=%d" % (
            player.id, nx, ny, abs(dx) + abs(dy), self.tick)

    def _attack(self, player, args):
        ensure_args(args, {"id", "action", "target"})
        target_id = decode_text(args, "target", required=True)
        target = self.require_player(target_id)
        if target.id == player.id:
            raise DomainError("ARG")
        if target.hp <= 0:
            raise DomainError("DEAD")
        if player.team == target.team and player.team != "solo":
            raise DomainError("TEAM")
        weapon_range, damage = WEAPONS[player.weapon]
        distance = player.distance_to(target)
        self.journal.record(self.snapshot())
        self.tick += 1
        if distance > weapon_range:
            return "OK ACT id=%s action=attack target=%s hit=0 distance=%d damage=0 hp=%d killed=0 tick=%d" % (
                player.id, target.id, distance, target.hp, self.tick)
        absorbed = min(target.armor, damage * 35 // 100)
        hp_loss = damage - absorbed
        target.armor -= min(target.armor, damage // 2)
        target.hp = max(0, target.hp - hp_loss)
        killed = 0
        if target.hp == 0:
            target.deaths += 1
            player.kills += 1
            killed = 1
        return "OK ACT id=%s action=attack target=%s hit=1 distance=%d damage=%d hp=%d killed=%d tick=%d" % (
            player.id, target.id, distance, hp_loss, target.hp, killed, self.tick)

    def _heal(self, player, args):
        ensure_args(args, {"id", "action"})
        if player.kits <= 0:
            raise DomainError("EMPTY")
        if player.hp >= 150:
            raise DomainError("FULL")
        self.journal.record(self.snapshot())
        player.kits -= 1
        player.hp = min(150, player.hp + 25)
        self.tick += 1
        return "OK ACT id=%s action=heal hp=%d kits=%d tick=%d" % (
            player.id, player.hp, player.kits, self.tick)

    def _retire(self, player, args):
        ensure_args(args, {"id", "action"})
        self.journal.record(self.snapshot())
        self.registry.remove(player.id)
        self.tick += 1
        return "OK ACT id=%s action=retire removed=1 alive=%d tick=%d" % (
            player.id, len(self.registry.alive()), self.tick)

    def zone(self, args):
        ensure_args(args, {"radius", "damage"})
        if not self.initialized:
            raise DomainError("STATE")
        radius = decode_int(args, "radius", required=True)
        damage = decode_int(args, "damage", 5)
        if not 1 <= radius <= self.size or not 1 <= damage <= 50:
            raise DomainError("ARG")
        if radius >= self.radius:
            raise DomainError("ZONE")
        self.journal.record(self.snapshot())
        self.radius = radius
        self.tick += 1
        affected = 0
        eliminated = 0
        for player in self.registry.all_sorted():
            if player.hp <= 0 or player.in_zone(radius):
                continue
            affected += 1
            player.hp = max(0, player.hp - damage)
            if player.hp == 0:
                player.deaths += 1
                eliminated += 1
        return "OK ZONE radius=%d damage=%d affected=%d eliminated=%d alive=%d tick=%d" % (
            radius, damage, affected, eliminated, len(self.registry.alive()), self.tick)

    def rollback(self, args):
        ensure_args(args, {"steps"})
        steps = decode_int(args, "steps", 1)
        if steps < 1:
            raise DomainError("RANGE")
        if self.journal.count() == 0:
            raise DomainError("EMPTY")
        if steps > self.journal.count():
            raise DomainError("RANGE")
        state = self.journal.rewind(steps)
        self.restore(state)
        return "OK ROLLBACK steps=%d tick=%d alive=%d journal=%d" % (
            steps, self.tick, len(self.registry.alive()), self.journal.count())

    def query(self, args):
        mode = decode_text(args, "mode", required=True)
        if mode == "id":
            ensure_args(args, {"mode", "id"})
            player = self.require_player(decode_text(args, "id", required=True))
            return metrics.player_line(player, self.radius)
        if mode == "filter":
            rows = search.filter_players(self.registry, args, self.radius)
            lines = ["OK FILTER n=%d" % len(rows)]
            lines.extend(metrics.player_line(player, self.radius) for player in rows)
            return "\n".join(lines)
        if mode == "top":
            rows = search.top_players(self.registry, args, self.radius)
            lines = ["OK TOP n=%d" % len(rows)]
            for position, player in enumerate(rows, 1):
                line = "RANK pos=%d id=%s score=%d kills=%d hp=%d" % (
                    position, player.id, player.score(self.radius),
                    player.kills, player.hp)
                lines.append(line)
            return "\n".join(lines)
        if mode == "stats":
            ensure_args(args, {"mode"})
            return metrics.stats_line(self.registry, self.tick, self.radius)
        raise DomainError("ARG")
