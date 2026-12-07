"""Indexed in-memory repository for species and sightings."""

from domain import MAX_SPECIES, MAX_OBS


class Registry:
    """Dictionary-backed store with a per-species sighting index."""

    def __init__(self):
        self.species = {}
        self.observations = {}
        self.by_species = {}
        self.counters = {"species": 0, "observations": 0, "units": 0, "points": 0}

    def species_count(self):
        return len(self.species)

    def add_species(self, species):
        if len(self.species) >= MAX_SPECIES or species.sid in self.species:
            return False
        self.species[species.sid] = species
        self.by_species[species.sid] = []
        self.counters["species"] = len(self.species)
        return True

    def get_species(self, sid):
        return self.species.get(sid)

    def drop_species(self, sid):
        species = self.species.pop(sid, None)
        if species is None:
            return None
        self.by_species.pop(sid, None)
        self.counters["species"] = len(self.species)
        return species

    def get_observation(self, oid):
        return self.observations.get(oid)

    def add_observation(self, observation):
        if len(self.observations) >= MAX_OBS or observation.oid in self.observations:
            return False
        if observation.sid not in self.species:
            return False
        self.observations[observation.oid] = observation
        self.by_species[observation.sid].append(observation.oid)
        self.counters["observations"] += 1
        self.counters["units"] += observation.count
        self.counters["points"] += observation.points
        return True

    def drop_observation(self, oid):
        observation = self.observations.pop(oid, None)
        if observation is None:
            return None
        bucket = self.by_species.get(observation.sid)
        if bucket is not None and oid in bucket:
            bucket.remove(oid)
        self.counters["observations"] -= 1
        self.counters["units"] -= observation.count
        self.counters["points"] -= observation.points
        return observation

    def replace_observation(self, observation):
        if self.drop_observation(observation.oid) is None:
            return False
        return self.add_observation(observation)

    def species_bucket(self, sid):
        return self.by_species.get(sid, [])

    def observations_for(self, sid):
        return [self.observations[oid] for oid in self.species_bucket(sid)
                if oid in self.observations]

    def all_observations(self):
        return [self.observations[oid] for oid in self.observations]
