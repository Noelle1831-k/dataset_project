"""Domain entities, vocabularies and canonical renderers."""

ROLES = ("assault", "recon", "support", "heavy")
ROLE_MULTIPLIER = {"assault": 2, "recon": 1, "support": 1, "heavy": 3}
TARGETS = {
    "grunt": {"hp": 8, "threat_drop": 5},
    "elite": {"hp": 18, "threat_drop": 10},
    "boss": {"hp": 40, "threat_drop": 20},
}
STATUSES = ("active", "alert", "critical")
SORT_ORDERS = ("score_desc", "score_asc", "id_asc", "call_asc", "threat_desc")
MAX_AGENTS = 128


def status_for_threat(threat):
    """Map a clamped threat value to a stable alert status."""
    if threat <= 24:
        return "active"
    if threat <= 59:
        return "alert"
    return "critical"


def build_agent(agent_id, call, role, zone, threat, ammo, medkits):
    """Construct a fully initialized agent record."""
    return {
        "id": agent_id,
        "call": call,
        "role": role,
        "zone": zone,
        "threat": threat,
        "ammo": ammo,
        "medkits": medkits,
        "status": status_for_threat(threat),
        "score": 0,
        "kills": 0,
        "shots": 0,
        "engagements": 0,
    }


def apply_threat(agent, drop):
    """Reduce threat without allowing a negative value."""
    agent["threat"] = max(0, agent["threat"] - drop)
    agent["status"] = status_for_threat(agent["threat"])


def agent_line(agent):
    """Render the canonical single-line agent representation."""
    return (
        f"AGENT id={agent['id']} call={agent['call']} role={agent['role']} "
        f"zone={agent['zone']} status={agent['status']} threat={agent['threat']} "
        f"ammo={agent['ammo']} medkits={agent['medkits']} score={agent['score']} "
        f"kills={agent['kills']} shots={agent['shots']} "
        f"engagements={agent['engagements']}"
    )


def rank_line(rank, agent):
    """Render a leaderboard row with immutable rank labeling."""
    return (
        f"RANK rank={rank} id={agent['id']} call={agent['call']} "
        f"role={agent['role']} status={agent['status']} score={agent['score']} "
        f"kills={agent['kills']} shots={agent['shots']}"
    )


def role_is_valid(role):
    """Small reusable invariant check for role values."""
    return role in ROLES


def target_is_valid(target):
    """Small reusable invariant check for hostile target values."""
    return target in TARGETS
