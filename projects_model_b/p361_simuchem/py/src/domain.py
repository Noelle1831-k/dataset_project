"""Chemical experiment entities and the integer reaction model."""

from dataclasses import dataclass

STATUS_READY = "READY"
STATUS_SIMULATED = "SIMULATED"

FIELD_LIMITS = {
    "atoms": (1, 500),
    "temp": (0, 1000),
    "pressure": (1, 1000),
    "catalyst": (0, 100),
}
DEFAULT_CYCLES = 1
MAX_CYCLES = 20


def clamp(low, high, value):
    """Clamp an integer to an inclusive range."""
    if value < low:
        return low
    if value > high:
        return high
    return value


def scaled_metrics(atoms, temp, pressure, catalyst, run_yield=None):
    """Return (yield, energy, score, stability, barrier) using integers only."""
    yield_bp = (atoms * 19 + catalyst * 41 + pressure * 7 + temp * 3) // 4
    if run_yield is None:
        yield_bp = clamp(0, 10000, yield_bp)
    else:
        yield_bp = clamp(0, 10000, run_yield)
    barrier = max(1, atoms * 5 + 220 - catalyst * 2 - (temp // 10))
    stability = 10000 - abs(temp - 350) * 7 - abs(pressure - 500) * 3
    stability = clamp(0, 10000, stability)
    headroom = max(0, 10000 - barrier * 20)
    score = (yield_bp * 6 + stability * 3 + headroom) // 10
    energy = (yield_bp * atoms + pressure * 13) // 100
    return yield_bp, energy, score, stability, barrier


@dataclass
class Reaction:
    """Mutable indexed experiment with stable derived statistics."""

    ident: str
    atoms: int
    temp: int
    pressure: int
    catalyst: int
    runs: int = 0
    last_yield: int = 0
    last_energy: int = 0
    score: int = 0
    status: str = STATUS_READY

    def rebalance(self):
        """Recompute READY state after creation or a condition update."""
        self.runs = 0
        self.last_yield = 0
        self.last_energy = 0
        self.status = STATUS_READY
        self.last_yield, self.last_energy, self.score, _, _ = scaled_metrics(
            self.atoms, self.temp, self.pressure, self.catalyst
        )
        return self


def build_reaction(ident, atoms, temp, pressure, catalyst):
    """Construct a validated READY experiment."""
    item = Reaction(ident, atoms, temp, pressure, catalyst)
    return item.rebalance()


def simulate(reaction, cycles):
    """Apply deterministic cycles and return the new simulation tuple."""
    base_yield, _, _, stability, barrier = scaled_metrics(
        reaction.atoms, reaction.temp, reaction.pressure, reaction.catalyst
    )
    run_yield = clamp(0, 10000, base_yield + cycles * 37)
    energy = (run_yield * reaction.atoms + reaction.pressure * 13) // 100 + cycles * 11
    headroom = max(0, 10000 - barrier * 20)
    score = (run_yield * 6 + stability * 3 + headroom) // 10
    reaction.runs += cycles
    reaction.last_yield = run_yield
    reaction.last_energy = energy
    reaction.score = score
    reaction.status = STATUS_SIMULATED
    return run_yield, energy, score
