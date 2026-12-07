"""Stateful deployment, strike policy, and mission transitions."""

import domain
from journal import JournalLog
from lexer import ensure_keys, require_id, require_int
from registry import Registry, RegistryError


class OperationError(Exception):
    """A policy, state, or command-argument failure."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class OperationEngine:
    """Owns the mission, registry, and journal for one CLI session."""

    def __init__(self):
        self.mission = None
        self.registry = Registry()
        self.journal = JournalLog()

    def initialize(self, pairs):
        """Reset all state and install the selected mission parameters."""
        ensure_keys(pairs, {"mission", "security", "alert_limit", "turn_limit"})
        mission_id = require_id(pairs, "mission")
        security = require_int(pairs, "security", 1, 1000)
        alert_limit = require_int(pairs, "alert_limit", 1, 1000)
        turn_limit = require_int(pairs, "turn_limit", 1, 200)
        self.mission = domain.make_mission(
            mission_id, security, alert_limit, turn_limit
        )
        self.registry = Registry()
        self.journal = JournalLog()
        return self.mission

    def _require_mission(self):
        if self.mission is None:
            raise OperationError("STATE")
        return self.mission

    def deploy(self, pairs):
        """Register exactly one agent or one target in the selected branch."""
        self._require_mission()
        has_agent = "agent" in pairs
        has_target = "target" in pairs
        if has_agent == has_target:
            raise OperationError("ARG")
        if has_agent:
            ensure_keys(pairs, {"agent", "stealth", "skill"})
            agent_id = require_id(pairs, "agent")
            stealth = require_int(pairs, "stealth", 0, 1000)
            skill = require_int(pairs, "skill", 0, 1000)
            agent = domain.make_agent(agent_id, stealth, skill)
            try:
                self.registry.add_agent(agent)
            except RegistryError as err:
                raise OperationError(err.code)
            self.journal.record_deploy("agent", agent_id)
            return "agent", agent
        ensure_keys(pairs, {"target", "guard", "value"})
        target_id = require_id(pairs, "target")
        guard = require_int(pairs, "guard", 0, 1000)
        value = require_int(pairs, "value", 1, 1000)
        target = domain.make_target(target_id, guard, value)
        try:
            self.registry.add_target(target)
        except RegistryError as err:
            raise OperationError(err.code)
        self.journal.record_deploy("target", target_id)
        return "target", target

    def strike(self, pairs):
        """Resolve one deterministic strike and update all affected counters."""
        mission = self._require_mission()
        ensure_keys(pairs, {"agent", "target"})
        agent_id = require_id(pairs, "agent")
        target_id = require_id(pairs, "target")
        if mission.status != domain.ACTIVE:
            raise OperationError("STATE")
        try:
            agent = self.registry.get_agent(agent_id)
            target = self.registry.get_target(target_id)
        except RegistryError as err:
            raise OperationError(err.code)
        if not target.active:
            raise OperationError("STATE")
        success = domain.is_success(agent, target, mission)
        silent = domain.is_silent(agent, target, mission) if success else False
        points = domain.points_for(target, silent) if success else 0
        exposure = domain.exposure_for(agent, target, mission)
        old_alert = mission.alert
        old_turn = mission.turn
        old_status = mission.status
        old_silent = mission.silent_hits
        old_score = agent.score
        old_strikes = agent.strikes
        old_detections = agent.detections
        old_target_active = target.active
        if success:
            target.active = False
            agent.strikes += 1
            agent.score += points
            if silent:
                mission.silent_hits += 1
        else:
            agent.detections += 1
        mission.alert += exposure
        mission.turn += 1
        mission.status = domain.resolve_status(mission, self.registry.active_targets())
        self.journal.record_strike(
            agent_id,
            target_id,
            old_score,
            old_strikes,
            old_detections,
            old_target_active,
            old_alert,
            old_turn,
            old_status,
            old_silent,
        )
        return {
            "agent": agent_id,
            "target": target_id,
            "result": "hit" if success else "miss",
            "silent": 1 if silent else 0,
            "points": points,
            "alert": mission.alert,
            "turn": mission.turn,
            "status": mission.status,
        }

    def rollback(self, steps):
        """Replay inverse journal entries under the active mission."""
        mission = self._require_mission()
        reverted = self.journal.rollback(steps, self.registry, mission)
        return reverted, mission
