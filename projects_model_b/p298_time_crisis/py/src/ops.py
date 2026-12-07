"""State-changing mission operations and their policy thresholds."""
from domain import (
    ROLE_MULTIPLIER,
    TARGETS,
    apply_threat,
    build_agent,
    status_for_threat,
)
from lexer import LexError, read_choice, read_int, read_token, require_keys
from registry import CapacityError

AMMO_CEILING = 9999
MEDKIT_CEILING = 999


class OperationError(Exception):
    """Semantic operation failure rendered as ERR <code>."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class OperationEngine:
    """Applies validated commands after capturing rollback snapshots."""

    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal

    def _capture(self):
        if not self.journal.capture(self.repository.snapshot()):
            raise OperationError("CAPACITY")

    def init_agent(self, args):
        require_keys(
            args,
            {"id", "call", "role", "zone", "threat", "ammo", "medkits"},
            ("id", "call", "role", "zone", "threat", "ammo", "medkits"),
        )
        agent_id = read_int(args, "id", 1, 999999)
        call = read_token(args, "call", upper=True)
        role = read_choice(args, "role", ("assault", "recon", "support", "heavy"))
        zone = read_token(args, "zone", lower=True)
        threat = read_int(args, "threat", 0, 100)
        ammo = read_int(args, "ammo", 0, 9999)
        medkits = read_int(args, "medkits", 0, 999)
        if self.repository.contains(agent_id):
            raise OperationError("DUPLICATE")
        self._capture()
        try:
            agent = build_agent(agent_id, call, role, zone, threat, ammo, medkits)
            self.repository.add(agent)
        except CapacityError as exc:
            raise OperationError("CAPACITY") from exc
        return f"OK INIT id={agent_id} status={status_for_threat(threat)} score=0"

    def engage(self, args):
        require_keys(args, {"id", "target", "shots", "power"}, ("id", "target", "shots", "power"))
        agent_id = read_int(args, "id", 1, 999999)
        target = read_choice(args, "target", ("grunt", "elite", "boss"))
        shots = read_int(args, "shots", 1, 100)
        power = read_int(args, "power", 1, 5)
        agent = self.repository.get(agent_id)
        if agent is None:
            raise OperationError("NOT_FOUND")
        if agent["ammo"] < shots:
            raise OperationError("NO_AMMO")
        damage = shots * power * ROLE_MULTIPLIER[agent["role"]]
        hp = TARGETS[target]["hp"]
        self._capture()
        agent["ammo"] -= shots
        agent["shots"] += shots
        agent["engagements"] += 1
        killed = 1 if damage >= hp else 0
        if killed:
            agent["kills"] += 1
            agent["score"] += hp * 10 + shots * power
            apply_threat(agent, TARGETS[target]["threat_drop"])
        else:
            agent["score"] += max(1, damage // 2)
        return (
            f"OK ENGAGE id={agent_id} target={target} kill={killed} "
            f"damage={damage} score={agent['score']} threat={agent['threat']} "
            f"ammo={agent['ammo']}"
        )

    def resupply(self, args):
        require_keys(args, {"id", "ammo", "medkits"}, ("id", "ammo", "medkits"))
        agent_id = read_int(args, "id", 1, 999999)
        ammo_add = read_int(args, "ammo", 0, 500)
        medkit_add = read_int(args, "medkits", 0, 50)
        if ammo_add == 0 and medkit_add == 0:
            raise LexError("BAD_ARG")
        agent = self.repository.get(agent_id)
        if agent is None:
            raise OperationError("NOT_FOUND")
        self._capture()
        agent["ammo"] = min(AMMO_CEILING, agent["ammo"] + ammo_add)
        agent["medkits"] = min(MEDKIT_CEILING, agent["medkits"] + medkit_add)
        return (
            f"OK RESUPPLY id={agent_id} ammo={agent['ammo']} "
            f"medkits={agent['medkits']} status={agent['status']}"
        )
