"""Stateful dungeon operations, policy thresholds and job orchestration."""
import lexer
import domain
import metrics
import search
from domain import Dungeon, Encounter


class OperationEngine:
    """Command handlers that mutate a Registry and its JournalLog."""

    def __init__(self, registry, log):
        self.registry = registry
        self.log = log

    def op_init(self, tokens):
        """Register a fresh dungeon blueprint."""
        if len(tokens) != 4:
            return ["ERR ARGS"]
        ident = tokens[1]
        if not lexer.valid_id(ident):
            return ["ERR BAD_ID"]
        depth = lexer.parse_int(tokens[2])
        gold = lexer.parse_int(tokens[3])
        if depth is None or gold is None:
            return ["ERR TYPE"]
        if not lexer.in_range(depth, lexer.MIN_DEPTH, lexer.MAX_DEPTH):
            return ["ERR RANGE"]
        if not lexer.in_range(gold, 0, lexer.MAX_GOLD):
            return ["ERR RANGE"]
        if self.registry.exists(ident):
            return ["ERR EXISTS"]
        self.registry.add(Dungeon(ident, depth, gold))
        return ["OK INIT %s %d %d" % (ident, depth, gold)]

    def op_place(self, tokens):
        """Install or overwrite one room encounter, snapshotting first."""
        if len(tokens) != 6:
            return ["ERR ARGS"]
        ident = tokens[1]
        if not lexer.valid_id(ident):
            return ["ERR BAD_ID"]
        room = lexer.parse_int(tokens[2])
        if room is None:
            return ["ERR TYPE"]
        dungeon = self.registry.get(ident)
        if dungeon is None:
            return ["ERR NO_DUNGEON"]
        kind = lexer.normalize_kind(tokens[3])
        if not domain.is_kind(kind):
            return ["ERR BAD_KIND"]
        threat = lexer.parse_int(tokens[4])
        reward = lexer.parse_int(tokens[5])
        if threat is None or reward is None:
            return ["ERR TYPE"]
        if not lexer.in_range(room, 1, dungeon.depth):
            return ["ERR BAD_ROOM"]
        if not lexer.in_range(threat, 0, lexer.MAX_THREAT):
            return ["ERR RANGE"]
        if not lexer.in_range(reward, 0, lexer.MAX_REWARD):
            return ["ERR RANGE"]
        self.log.record(ident, "PLACE", dungeon.snapshot())
        dungeon.rooms[room - 1] = Encounter(kind, threat, reward)
        return ["OK PLACE %s %d %s %d %d" % (ident, room, kind, threat, reward)]

    def op_delve(self, tokens):
        """Tick through rooms in order with a party power budget."""
        if len(tokens) != 3:
            return ["ERR ARGS"]
        ident = tokens[1]
        if not lexer.valid_id(ident):
            return ["ERR BAD_ID"]
        power = lexer.parse_int(tokens[2])
        if power is None:
            return ["ERR TYPE"]
        dungeon = self.registry.get(ident)
        if dungeon is None:
            return ["ERR NO_DUNGEON"]
        if not lexer.in_range(power, 0, lexer.MAX_POWER):
            return ["ERR RANGE"]
        snap = dungeon.snapshot()
        budget = power
        cleared = 0
        loot = 0
        outcome = "CLEAR"
        slot = 0
        while slot < dungeon.depth:
            room = dungeon.rooms[slot]
            slot += 1
            if room is None:
                continue
            effort = room.effective_threat()
            if budget < effort:
                outcome = "DEFEAT"
                break
            budget -= effort // 4
            cleared += 1
            loot += room.reward
        if outcome == "DEFEAT":
            score = cleared * 100 + loot // 2
        else:
            score = cleared * 100 + loot + dungeon.gold // 10
        self.log.record(ident, "DELVE", snap)
        dungeon.runs += 1
        dungeon.last_score = score
        dungeon.last_outcome = outcome
        dungeon.total_cleared += cleared
        return ["RUN %s %s %d %d %d" % (ident, outcome, cleared, loot, score)]

    def op_undo(self, tokens):
        """Replay the newest snapshot of one dungeon."""
        if len(tokens) != 2:
            return ["ERR ARGS"]
        ident = tokens[1]
        if not lexer.valid_id(ident):
            return ["ERR BAD_ID"]
        dungeon = self.registry.get(ident)
        if dungeon is None:
            return ["ERR NO_DUNGEON"]
        entry = self.log.pop(ident)
        if entry is None:
            return ["ERR NO_HISTORY"]
        dungeon.restore(entry["snapshot"])
        return ["UNDO %s %s %d" % (ident, entry["op"], entry["seq"])]

    def op_eval(self, tokens):
        """Balance report: risk share in basis points plus alert count."""
        if len(tokens) != 2:
            return ["ERR ARGS"]
        ident = tokens[1]
        if not lexer.valid_id(ident):
            return ["ERR BAD_ID"]
        dungeon = self.registry.get(ident)
        if dungeon is None:
            return ["ERR NO_DUNGEON"]
        info = metrics.rollup(dungeon)
        balance = metrics.balance_bp(info["threat_sum"], info["reward_sum"])
        risky = metrics.risky_count(dungeon, domain.ALERT_THREAT)
        return [
            "EVAL %s rooms=%d filled=%d threat_avg=%d reward_avg=%d balance=%d risky=%d verdict=%s"
            % (
                ident,
                info["depth"],
                info["filled"],
                info["threat_avg"],
                info["reward_avg"],
                balance,
                risky,
                self.verdict(balance),
            )
        ]

    def verdict(self, balance):
        """Threshold policy over the balance basis points."""
        if balance < domain.BALANCE_LOW:
            return "REWARD_HEAVY"
        if balance > domain.BALANCE_HIGH:
            return "DANGER_HEAVY"
        return "BALANCED"

    def op_query(self, tokens):
        """Inspection modes: state, rooms, journal and top-K."""
        if len(tokens) != 3 and len(tokens) != 4:
            return ["ERR ARGS"]
        ident = tokens[1]
        if not lexer.valid_id(ident):
            return ["ERR BAD_ID"]
        dungeon = self.registry.get(ident)
        if dungeon is None:
            return ["ERR NO_DUNGEON"]
        mode = tokens[2].lower()
        if mode == "top":
            if len(tokens) != 4:
                return ["ERR ARGS"]
            limit = lexer.parse_int(tokens[3])
            if limit is None:
                return ["ERR TYPE"]
            if not lexer.in_range(limit, 1, lexer.MAX_DEPTH):
                return ["ERR RANGE"]
            rows = search.top_rooms(dungeon, limit)
            lines = ["TOP %s k=%d shown=%d" % (ident, limit, len(rows))]
            rank = 0
            for slot, room in rows:
                rank += 1
                lines.append(
                    "RANK %d %d %s %d %d"
                    % (rank, slot, room.kind, room.threat, room.reward)
                )
            return lines
        if len(tokens) != 3:
            return ["ERR ARGS"]
        if mode == "state":
            return [metrics.fmt_state(dungeon)]
        if mode == "rooms":
            lines = []
            for slot, room in search.room_scan(dungeon):
                if room is None:
                    lines.append("ROOM %d EMPTY" % slot)
                else:
                    lines.append(
                        "ROOM %d %s %d %d" % (slot, room.kind, room.threat, room.reward)
                    )
            return lines
        if mode == "journal":
            lines = ["JOURNAL %s entries=%d" % (ident, self.log.size(ident))]
            for seq, op in self.log.listing(ident):
                lines.append("ENTRY %d %s" % (seq, op))
            return lines
        return ["ERR BAD_QUERY"]

    def op_stats(self, tokens):
        """Global rollup across every registered dungeon."""
        if len(tokens) != 1:
            return ["ERR ARGS"]
        scored = self.registry.scored()
        scores = []
        for item in scored:
            scores.append(item.last_score)
        leader = self.registry.leader()
        counts = {
            "dungeons": self.registry.count(),
            "runs": self.registry.sum_runs(),
            "cleared": self.registry.sum_cleared(),
            "best": None,
            "best_score": 0,
            "mean": metrics.mean_score(scores),
            "median": metrics.median_score(scores),
        }
        if leader is not None:
            counts["best"] = leader.ident
            counts["best_score"] = leader.last_score
        return [metrics.fmt_stats(counts)]
