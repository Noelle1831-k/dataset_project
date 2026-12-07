"""Strategy entities, archetype policy and integer rate math."""
ARCHETYPES = ("AGGRO", "CONTROL", "ECON", "TEMPO")
def normalize_archetype(text):
    """Uppercase and validate an archetype token."""
    value = text.upper()
    return value if value in ARCHETYPES else None
def rate_bps(games, wins):
    """Return floor win rate in basis points (non-negative inputs only)."""
    return 0 if games == 0 else (wins * 10000) // games
def make_strategy(sid, name, archetype, games, wins):
    """Build and validate one strategy record."""
    if not sid or not name:
        raise ValueError("ERR ARG")
    if archetype not in ARCHETYPES:
        raise ValueError("ERR DOMAIN")
    if games < 0 or wins < 0 or wins > games:
        raise ValueError("ERR DOMAIN")
    return {"id": sid, "name": name, "archetype": archetype,
            "games": games, "wins": wins, "rate": rate_bps(games, wins)}
def check_delta(games, wins, dg, dw):
    """Validate a signed mutation and return its new totals."""
    ng, nw = games + dg, wins + dw
    if ng < 0 or nw < 0 or nw > ng:
        raise ValueError("ERR DOMAIN")
    return ng, nw
def public_row(item):
    """Render the canonical detail fields of a strategy."""
    return (f"{item['id']} name={item['name']} archetype={item['archetype']} "
            f"games={item['games']} wins={item['wins']} rate={item['rate']}")
