"""Stateful command operations, policy gates and mutation rules."""

import lexer
import domain


class OperationEngine:
    """Owns campaign mutations and delegates replay to the journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _state_error(self):
        """Guard used by every post-INIT mutation."""
        if not self.registry.ready():
            return "ERR STATE"
        return None

    def handle_init(self, args):
        """Create the one allowed campaign configuration."""
        if self.registry.ready():
            return ["ERR STATE"]
        stray = lexer.reject_unknown(args, {"districts", "budget"})
        if stray is not None:
            return ["ERR SYNTAX " + stray]
        ok, districts, code = lexer.require_int(args, "districts", 2, domain.MAX_DISTRICTS)
        if not ok:
            return [code]
        ok, budget, code = lexer.require_int(args, "budget", 0, domain.MAX_BUDGET)
        if not ok:
            return [code]
        self.registry.bind(domain.build_campaign(districts, budget))
        camp = self.registry.campaign
        return ["OK INIT districts=%d budget=%d turn=%d" % (camp.districts, camp.budget, camp.turn)]

    def handle_recruit(self, args):
        """Register a vigilante after validating every supplied field."""
        code = self._state_error()
        if code is not None:
            return [code]
        stray = lexer.reject_unknown(args, {"id", "skill", "stealth"})
        if stray is not None:
            return ["ERR SYNTAX " + stray]
        ok, vid, code = lexer.require_id(args)
        if not ok:
            return [code]
        ok, skill, code = lexer.require_int(args, "skill", domain.MIN_STAT, domain.MAX_STAT)
        if not ok:
            return [code]
        ok, stealth, code = lexer.require_int(args, "stealth", domain.MIN_STAT, domain.MAX_STAT)
        if not ok:
            return [code]
        if self.registry.has(vid):
            return ["ERR DUPLICATE " + vid]
        self.journal.capture(self.registry)
        vig = domain.build_vigilante(vid, skill, stealth)
        self.registry.add(vig)
        return ["OK RECRUIT id=%s skill=%d stealth=%d weapon=%d score=%d heat=%d"
                % (vid, skill, stealth, vig.weapon, vig.score, vig.heat)]

    def handle_deploy(self, args):
        """Resolve a single mission tick using exact integer arithmetic."""
        code = self._state_error()
        if code is not None:
            return [code]
        camp = self.registry.campaign
        stray = lexer.reject_unknown(args, {"id", "district", "threat"})
        if stray is not None:
            return ["ERR SYNTAX " + stray]
        ok, vid, code = lexer.require_id(args)
        if not ok:
            return [code]
        ok, district, code = lexer.require_int(args, "district", 1, camp.districts)
        if not ok:
            return [code]
        ok, threat, code = lexer.require_int(args, "threat", 1, 10)
        if not ok:
            return [code]
        vig = self.registry.get(vid)
        if vig is None:
            return ["ERR NOTFOUND " + vid]
        if vig.heat >= domain.HEAT_LOCKDOWN:
            return ["ERR ALERT %s heat=%d" % (vid, vig.heat)]
        self.journal.capture(self.registry)
        margin = vig.effective() - threat * 4
        if margin > 0:
            gained = 5 + margin * 2
            if threat >= 7:
                gained += 4
            outcome = "WIN"
            vig.captures += 1
            camp.budget += 12 + threat * 2
            vig.add_heat(threat * 2)
        elif margin == 0:
            gained = threat
            outcome = "HOLD"
            camp.budget += 4
            vig.add_heat(threat * 2)
        else:
            lost = min(-margin, vig.score)
            gained = -lost
            outcome = "LOSS"
            camp.budget = max(0, camp.budget - min(camp.budget, threat))
            vig.add_heat(threat * 3)
        vig.add_score(gained)
        vig.deployments += 1
        camp.turn += 1
        return ["OK DEPLOY id=%s outcome=%s district=%d threat=%d gained=%d score=%d heat=%d budget=%d alert=%s"
                % (vid, outcome, district, threat, gained, vig.score, vig.heat, camp.budget, vig.alert_label())]

    def handle_upgrade(self, args):
        """Spend campaign budget to raise one combat track."""
        code = self._state_error()
        if code is not None:
            return [code]
        stray = lexer.reject_unknown(args, {"id", "track", "points"})
        if stray is not None:
            return ["ERR SYNTAX " + stray]
        ok, vid, code = lexer.require_id(args)
        if not ok:
            return [code]
        ok, track, code = lexer.require_track(args, domain.TRACKS)
        if not ok:
            return [code]
        ok, points, code = lexer.require_int(args, "points", 1, 5)
        if not ok:
            return [code]
        vig = self.registry.get(vid)
        if vig is None:
            return ["ERR NOTFOUND " + vid]
        value = domain.track_value(vig, track) + points
        if value > domain.TRACK_CAP[track]:
            return ["ERR LIMIT " + track]
        cost = domain.UPGRADE_COST[track] * points
        camp = self.registry.campaign
        if cost > camp.budget:
            return ["ERR BUDGET need=%d have=%d" % (cost, camp.budget)]
        self.journal.capture(self.registry)
        domain.set_track(vig, track, value)
        camp.budget -= cost
        return ["OK UPGRADE id=%s track=%s value=%d cost=%d budget=%d"
                % (vid, track, value, cost, camp.budget)]

    def handle_rollback(self, args):
        """Replay back the requested number of journaled mutations."""
        stray = lexer.reject_unknown(args, {"steps"})
        if stray is not None:
            return ["ERR SYNTAX " + stray]
        ok, steps, code = lexer.require_int(args, "steps", 1, 64)
        if not ok:
            return [code]
        if not self.registry.ready():
            return ["ERR STATE"]
        ok, turn = self.journal.replay(self.registry, steps)
        if not ok:
            return [turn]
        return ["OK ROLLBACK steps=%d restored=%d turn=%d" % (steps, turn, turn)]
