"""Core entity containers: species registry and run record storage."""

from parser import MAX_RUNS, MAX_SPECIES


class Species:
    """Immutable parameter set for one chemical species."""

    def __init__(self, sid, atoms, bond_energy, entropy, barrier):
        self.sid = sid
        self.atoms = atoms
        self.bond_energy = bond_energy
        self.entropy = entropy
        self.barrier = barrier


class RunRecord:
    """One completed reaction simulation."""

    def __init__(self, run_id, reactant, catalyst, delta_e, activation, rate, yield_pct, verdict):
        self.run_id = run_id
        self.reactant = reactant
        self.catalyst = catalyst
        self.delta_e = delta_e
        self.activation = activation
        self.rate = rate
        self.yield_pct = yield_pct
        self.verdict = verdict


class Store:
    """Holds species (indexed by id) and run records in insertion order."""

    def __init__(self):
        self.species = {}
        self.runs = []
        self.next_run_id = 1

    def reset(self):
        self.species = {}
        self.runs = []
        self.next_run_id = 1

    def species_count(self):
        return len(self.species)

    def has_species(self, sid):
        return sid in self.species

    def get_species(self, sid):
        return self.species.get(sid)

    def can_add_species(self, sid):
        """Capacity check: replacement of an existing id never overflows."""
        if sid in self.species:
            return True
        return len(self.species) < MAX_SPECIES

    def put_species(self, sp):
        existed = sp.sid in self.species
        self.species[sp.sid] = sp
        return existed

    def remove_species(self, sid):
        if sid in self.species:
            del self.species[sid]
            return True
        return False

    def add_run(self, rec):
        if len(self.runs) >= MAX_RUNS:
            return False
        self.runs.append(rec)
        if rec.run_id >= self.next_run_id:
            self.next_run_id = rec.run_id + 1
        return True

    def run_count(self):
        return len(self.runs)

    def find_run(self, run_id):
        for rec in self.runs:
            if rec.run_id == run_id:
                return rec
        return None

    def pop_run(self):
        if len(self.runs) == 0:
            return None
        return self.runs.pop()
