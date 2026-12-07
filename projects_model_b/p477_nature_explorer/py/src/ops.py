"""Stateful mutation handlers with validation, journaling and undo replay."""

from domain import (MAX_JOURNAL, WEATHERS, CONF_LOW, CONF_HIGH,
                    COUNT_LOW, COUNT_HIGH, score_points,
                    build_species, build_observation)
from lexer import to_int, pick_enum


class OperationEngine:
    """Applies protocol mutations to a registry while recording undo steps."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register_species(self, kv):
        species = build_species(kv)
        if species is None:
            return "BAD_ARG", None
        if self.registry.get_species(species.sid) is not None:
            return "DUP", None
        if not self.registry.add_species(species):
            return "LIMIT", None
        self.journal.push({"kind": "species_add", "sid": species.sid})
        return "OK", {"sid": species.sid, "rarity": species.rarity}

    def observe(self, kv):
        if set(kv.keys()) != {"oid", "sid", "count", "conf", "weather"}:
            return "BAD_ARG", None
        species = self.registry.get_species(kv["sid"])
        if species is None:
            return "NOTFOUND", None
        if self.registry.get_observation(kv["oid"]) is not None:
            return "DUP", None
        observation = build_observation(kv, species)
        if observation is None:
            return "BAD_ARG", None
        if not self.registry.add_observation(observation):
            return "LIMIT", None
        self.journal.push({"kind": "obs_add", "oid": observation.oid})
        return "OK", {"oid": observation.oid, "points": observation.points}

    def update(self, kv):
        if "oid" not in kv or set(kv.keys()) - {"oid", "count", "conf", "weather"}:
            return "BAD_ARG", None
        if len(kv) == 1:
            return "BAD_ARG", None
        observation = self.registry.get_observation(kv["oid"])
        if observation is None:
            return "NOTFOUND", None
        revised = observation.clone()
        if "count" in kv:
            ok, count = to_int(kv["count"], COUNT_LOW, COUNT_HIGH)
            if not ok:
                return "BAD_ARG", None
            revised.count = count
        if "conf" in kv:
            ok, conf = to_int(kv["conf"], CONF_LOW, CONF_HIGH)
            if not ok:
                return "BAD_ARG", None
            revised.conf = conf
        if "weather" in kv:
            weather = pick_enum(kv["weather"], WEATHERS)
            if weather is None:
                return "BAD_ARG", None
            revised.weather = weather
        species = self.registry.get_species(revised.sid)
        revised.points = score_points(species.rarity, revised.count, revised.conf)
        self.journal.push({"kind": "obs_update", "obs": observation.clone()})
        self.registry.replace_observation(revised)
        return "OK", {"oid": revised.oid, "points": revised.points}

    def remove(self, kv):
        if set(kv.keys()) != {"oid"}:
            return "BAD_ARG", None
        observation = self.registry.get_observation(kv["oid"])
        if observation is None:
            return "NOTFOUND", None
        self.journal.push({"kind": "obs_remove", "obs": observation.clone()})
        self.registry.drop_observation(observation.oid)
        return "OK", {"oid": observation.oid}

    def rollback(self, kv):
        if set(kv.keys()) != {"n"}:
            return "BAD_ARG", None
        ok, count = to_int(kv["n"], 1, MAX_JOURNAL)
        if not ok:
            return "BAD_ARG", None
        if count > self.journal.depth():
            return "RANGE", None
        for _ in range(count):
            self._revert(self.journal.pop_last())
        return "OK", {"undone": count, "depth": self.journal.depth()}

    def _revert(self, entry):
        if entry is None:
            return
        kind = entry["kind"]
        if kind == "species_add":
            self.registry.drop_species(entry["sid"])
        elif kind == "obs_add":
            self.registry.drop_observation(entry["oid"])
        elif kind == "obs_update":
            self.registry.replace_observation(entry["obs"].clone())
        elif kind == "obs_remove":
            self.registry.add_observation(entry["obs"].clone())
