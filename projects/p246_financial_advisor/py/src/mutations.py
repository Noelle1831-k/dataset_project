"""State transitions: create, advise, delete and tick advancement."""

from store import HISTORY_LIMIT


def risk_target(risk):
    """Preferred equity+alt exposure in basis points for a risk band."""
    table = [0, 2000, 4000, 5500, 7000, 8500]
    if risk < 1 or risk > 5:
        return table[3]
    return table[risk]


def alignment_points(risk, equity_bp, alt_bp):
    """Reward allocations whose growth sleeve matches the risk band."""
    target = risk_target(risk)
    actual = equity_bp + alt_bp
    gap = actual - target
    if gap < 0:
        gap = -gap
    if gap >= 4000:
        return 0
    return (4000 - gap) * 100 // 4000


def coverage_points(capital, goal, equity_bp, alt_bp):
    """Reward plans that plausibly close the gap between capital and goal."""
    if goal <= 0:
        return 250
    growth_bp = (equity_bp + alt_bp) * 3
    projected = capital * (10000 + growth_bp) // 10000
    if projected >= goal:
        return 400
    shortfall = goal - projected
    ratio = projected * 1000 // goal
    return ratio * 300 // 1000


def diversity_points(alloc):
    """Bonus for spreading capital over several non-zero sleeves."""
    used = 0
    for part in alloc:
        if part > 0:
            used += 1
    return used * 50


def score_plan(client, alloc):
    """Deterministic integer plan score clamped into the 0..1000 band."""
    equity_bp = alloc[2]
    alt_bp = alloc[3]
    base = alignment_points(client.risk, equity_bp, alt_bp)
    cover = coverage_points(client.capital, client.goal, equity_bp, alt_bp)
    bonus = diversity_points(alloc)
    total = base + cover + bonus
    if total < 0:
        total = 0
    if total > 1000:
        total = 1000
    return total


def add_client(store, cid, name, risk, capital, goal):
    """Register a new client, refusing duplicates and overflow."""
    if cid in store.by_id:
        return "DUP"
    if store.active_count() >= store.capacity:
        return "CAP"
    from store import Client

    client = Client(cid, name, risk, capital, goal)
    store.add(client)
    entry = {"kind": "ADDCLIENT", "cid": cid, "before": None}
    store.push_history(entry)
    return None


def advise(store, cid, alloc):
    """Apply an allocation plan and recompute the client score."""
    client = store.find(cid)
    if client is None:
        return "NOTFOUND"
    if not client.active:
        return "INACTIVE"
    previous = list(client.alloc)
    previous_score = client.score
    client.alloc = list(alloc)
    client.score = score_plan(client, alloc)
    entry = {
        "kind": "ADVISE",
        "cid": cid,
        "before_alloc": previous,
        "before_score": previous_score,
    }
    store.push_history(entry)
    return None


def delete_client(store, cid):
    """Deactivate a client, keeping the record for auditability."""
    client = store.find(cid)
    if client is None:
        return "NOTFOUND"
    if not client.active:
        return "INACTIVE"
    client.active = False
    entry = {"kind": "DELCLIENT", "cid": cid, "before_active": True}
    store.push_history(entry)
    return None


def advance(store, steps):
    """Run the deterministic tick simulation over every active client."""
    before_tick = store.tick
    before_wealth = store.wealth
    caps = []
    for cl in store.clients:
        caps.append((cl.cid, cl.capital))
    n = 0
    while n < steps:
        store.tick += 1
        for cl in store.clients:
            if not cl.active:
                continue
            growth_bp = (cl.alloc[2] + cl.alloc[3]) * cl.risk
            gain = cl.capital * growth_bp // 1000000
            cl.capital += gain
            fee = cl.score * cl.capital // 100000
            store.wealth += fee
        n += 1
    entry = {
        "kind": "STEP",
        "before_tick": before_tick,
        "before_wealth": before_wealth,
        "caps": caps,
    }
    store.push_history(entry)
    return None
