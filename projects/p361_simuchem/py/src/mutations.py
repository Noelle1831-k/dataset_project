"""State transitions: species registration and reaction simulation."""

from store import RunRecord


def compute_barrier(barrier, catalyst_factor):
    """Catalyst reduces the activation barrier by catalystFactor basis points."""
    scaled = barrier * (1000 - catalyst_factor)
    return scaled // 1000


def compute_delta(reactant, catalyst):
    """Energy difference between reactant and catalyst bond energies."""
    return reactant.bond_energy - catalyst.bond_energy


def compute_activation(reactant, catalyst, temp_c, pressure_kpa, catalyst_factor):
    """Total activation cost in integer kJ/mol units."""
    barrier_eff = compute_barrier(reactant.barrier, catalyst_factor)
    thermal = temp_c * 3
    compression = pressure_kpa // 50
    return barrier_eff + reactant.entropy + thermal + compression


def compute_yield(activation):
    """Percentage yield, saturating at 100 and collapsing past the cutoff."""
    if activation >= 90000:
        return 0
    pct = (activation * 100) // 90000
    if pct > 100:
        return 100
    return pct


def compute_rate(reactant, catalyst, activation):
    """Reaction rate index, capped for stable output."""
    base = (reactant.atoms + catalyst.atoms) * 1000
    rate = base + activation
    if rate > 10000000:
        return 10000000
    return rate


def classify(delta_e):
    """Verdict category from the sign of the energy delta."""
    if delta_e > 0:
        return "EXERGIC"
    if delta_e < 0:
        return "ENDERGIC"
    return "NEUTRAL"


def register_species(store, sid, atoms, bond_energy, entropy, barrier):
    """Replace or insert a species record. Returns the previous record or None."""
    from store import Species
    previous = store.get_species(sid)
    store.put_species(Species(sid, atoms, bond_energy, entropy, barrier))
    return previous


def simulate_run(store, reactant_id, catalyst_id, temp_c, pressure_kpa, catalyst_factor):
    """Compute and store a run record. Returns the record or an error token."""
    reactant = store.get_species(reactant_id)
    catalyst = store.get_species(catalyst_id)
    if reactant is None or catalyst is None:
        return "NOENT"
    if store.run_count() >= 512:
        return "LIMIT"
    delta_e = compute_delta(reactant, catalyst)
    activation = compute_activation(reactant, catalyst, temp_c, pressure_kpa, catalyst_factor)
    rate = compute_rate(reactant, catalyst, activation)
    yield_pct = compute_yield(activation)
    verdict = classify(delta_e)
    rec = RunRecord(store.next_run_id, reactant_id, catalyst_id,
                    delta_e, activation, rate, yield_pct, verdict)
    store.add_run(rec)
    return rec
