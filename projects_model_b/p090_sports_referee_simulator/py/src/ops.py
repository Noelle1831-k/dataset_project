"""Stateful referee operations: stepping, flagging and policy thresholds."""
import domain
from lexer import LexError


class OperationEngine:
    """Applies match mutations while recording rollback snapshots."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal
        self.match = None

    def attached(self):
        """True when a match currently exists."""
        return self.match is not None

    def init_match(self, home, away, mode):
        """Create the match; duplicate initialisation is rejected."""
        if self.match is not None:
            raise LexError("DUP", "INIT")
        match = domain.build_match(home, away, mode)
        if match is None:
            raise LexError("ARG", "teams")
        self.match = match
        self.registry.bind(match)
        self.journal.record("INIT", None, match, 0)
        return "OK INIT %s %s %s" % (home, away, mode)

    def step(self, count):
        """Advance the clock and spread deterministic incident pressure."""
        match = self._require()
        weight = domain.MODE_WEIGHT[match.mode]
        incidents = count * weight
        snapshot = match.snapshot()
        self.journal.push(snapshot, "STEP")
        base_tick = match.tick
        match.tick = base_tick + count
        for offset in range(incidents):
            ident = match.home if (base_tick + offset) % 2 == 0 else match.away
            team = self.registry.lookup(ident)
            team.discipline += 20
            team.clamp()
        line = "OK STEP %d %d" % (match.tick, incidents)
        self.journal.record("STEP", None, match, incidents)
        return line

    def flag(self, ident, kind):
        """Issue a decision against a team and apply mode-scaled discipline."""
        match = self._require()
        team = self.registry.lookup(ident)
        if team is None:
            raise LexError("NOTFOUND", ident)
        self.journal.push(match.snapshot(), "FLAG")
        penalty = domain.penalty_for(kind, match.mode)
        before = team.discipline
        team.discipline += penalty
        team.clamp()
        match.flags += 1
        escalated = 0
        if kind == "FOUL":
            team.fouls += 1
            match.fouls += 1
        elif kind == "OFFSIDE":
            team.offsides += 1
        elif kind == "TIME":
            team.times += 1
        elif kind == "CARD":
            team.cards += 1
            match.cards += 1
            if team.cards % domain.CARDS_THRESHOLD == 0:
                team.discipline += domain.CARD_ESCALATION
                team.clamp()
                escalated = 1
        elif kind == "GOAL":
            team.goals += 1
            match.goals += 1
        if before < domain.ALERT_THRESHOLD <= team.discipline:
            match.alerts += 1
            escalated = 1
        self.journal.record("FLAG", ident, match, penalty)
        self.last_escalation = escalated
        return "OK FLAG %s %s disc=%d cards=%d goals=%d esc=%d" % (
            ident, kind, team.discipline, team.cards, team.goals, escalated)

    def undo(self):
        """Restore the most recent snapshot, or report an empty journal."""
        self._require()
        snap = self.journal.pop()
        if snap is None:
            raise LexError("EMPTY", "UNDO")
        self.match.restore(snap)
        self.journal.record("UNDO", None, self.match, 0)
        return "OK UNDO %d" % self.match.tick

    def state(self):
        """Render the canonical match state line."""
        match = self._require()
        home = self.registry.lookup(match.home)
        away = self.registry.lookup(match.away)
        return "STATE tick=%d mode=%s %s=%d/%d %s=%d/%d" % (
            match.tick, match.mode, match.home, home.goals, home.discipline,
            match.away, away.goals, away.discipline)

    def _require(self):
        """Guard clause for commands that need an active match."""
        if self.match is None:
            raise LexError("STATE", "no match")
        return self.match
