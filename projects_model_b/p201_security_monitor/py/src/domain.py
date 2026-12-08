"""Domain entities, threat policy constants and flow builders."""

from dataclasses import dataclass, replace

PROTO_BASE = {"tcp": 20, "udp": 12, "icmp": 8}
SENSITIVE_PORTS = (22, 23, 445, 3389)
SEVERITY_BANDS = ((3000, "CRITICAL"), (1500, "HIGH"), (600, "MEDIUM"), (0, "LOW"))
SEVERITY_ORDER = ("CRITICAL", "HIGH", "MEDIUM", "LOW")
ALERT_SCORE = 1500
SCORE_CAP = 10000
VOLUME_CAP = 4000


@dataclass
class Flow:
    """One observed network flow with its derived threat posture."""

    flow_id: str
    src: str
    dst: str
    proto: str
    nbytes: int
    port: int
    score: int
    severity: str
    alert: int


def score_flow(proto, nbytes, port):
    """Compute the capped integer threat score for a flow."""
    volume = min(VOLUME_CAP, (nbytes // 1024) * 3)
    if port < 1024:
        port_points = 30
    elif port >= 49152:
        port_points = 10
    else:
        port_points = 0
    service_points = 150 if port in SENSITIVE_PORTS else 0
    total = PROTO_BASE[proto] + volume + port_points + service_points
    return min(SCORE_CAP, total)


def severity_for(score):
    """Map a score onto its severity label."""
    for floor, label in SEVERITY_BANDS:
        if score >= floor:
            return label
    return "LOW"


def alert_for(score):
    """Return 1 when the score crosses the alerting threshold."""
    return 1 if score >= ALERT_SCORE else 0


def build_flow(flow_id, src, dst, proto, nbytes, port):
    """Assemble a fully scored flow entity."""
    score = score_flow(proto, nbytes, port)
    return Flow(flow_id, src, dst, proto, nbytes, port, score, severity_for(score), alert_for(score))


def rescore_flow(flow, nbytes):
    """Return a copy of a flow after a byte-volume revision."""
    score = score_flow(flow.proto, nbytes, flow.port)
    return replace(flow, nbytes=nbytes, score=score, severity=severity_for(score), alert=alert_for(score))


def clone_flow(flow):
    """Deep-enough copy used by journal snapshots."""
    return replace(flow)
