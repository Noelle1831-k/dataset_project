"""Stateful roster operations, policy rules, and journal recording."""

from domain import DomainError, make_hero, make_party
from journal import Journal
from lexer import decode_int, decode_list, require_id
from metrics import score_components
from registry import Registry


COMMAND_KEYS = {
    "REGISTER": {"id", "role", "power", "synergy"},
    "FORM": {"party", "members"},
    "UPDATE": {"id", "power", "synergy"},
    "REMOVE": {"id"},
    "EVAL": {"party"},
    "RANK": {"top"},
    "ROLLBACK": {"step"},
}


def check_keys(args, allowed, required):
    """Reject unknown keys and enforce every mandatory key."""
    if not set(args.keys()).issubset(set(allowed)):
        raise DomainError("ERR ARG")
    if not set(required).issubset(args.keys()):
        raise DomainError("ERR ARG")


class OperationEngine:
    """Coordinates the repository, party map, and snapshot journal."""

    def __init__(self):
        self.registry = Registry()
        self.parties = {}
        self.journal = Journal()
        self.journal.record(self.registry, self.parties, "init")

    @property
    def step(self):
        """Current committed revision."""
        return self.journal.current_step()

    def _record(self, label):
        return self.journal.record(self.registry, self.parties, label)

    def register(self, args):
        """Create a hero from validated command arguments."""
        check_keys(args, COMMAND_KEYS["REGISTER"], COMMAND_KEYS["REGISTER"])
        hero_id = require_id(args["id"])
        power = decode_int(args["power"])
        synergy = decode_int(args["synergy"])
        hero = make_hero(hero_id, args["role"], power, synergy, self.step + 1)
        self.registry.add(hero)
        self._record("register")
        return [f"OK REGISTER id={hero.hero_id} role={hero.role} "
                f"power={hero.power} synergy={hero.synergy}"]

    def form(self, args):
        """Create a legal party from three to five distinct heroes."""
        check_keys(args, COMMAND_KEYS["FORM"], COMMAND_KEYS["FORM"])
        party_id = require_id(args["party"])
        if party_id in self.parties:
            raise DomainError("ERR DUPLICATE")
        members = decode_list(args["members"], 3, 5)
        heroes = [self.registry.require(member) for member in members]
        party = make_party(party_id, members, self.step + 1)
        self.parties[party_id] = party
        self._record("form")
        result = score_components(heroes)
        return [f"OK FORM party={party.party_id} score={result['score']} "
                f"members={len(members)}"]

    def update(self, args):
        """Change one or both numeric attributes of a registered hero."""
        check_keys(args, COMMAND_KEYS["UPDATE"], {"id"})
        if "power" not in args and "synergy" not in args:
            raise DomainError("ERR ARG")
        hero_id = require_id(args["id"])
        power = decode_int(args["power"]) if "power" in args else None
        synergy = decode_int(args["synergy"]) if "synergy" in args else None
        hero = self.registry.update(hero_id, power, synergy)
        self._record("update")
        return [f"OK UPDATE id={hero.hero_id} power={hero.power} "
                f"synergy={hero.synergy}"]

    def remove(self, args):
        """Remove a hero and dissolve every party that relied on it."""
        check_keys(args, COMMAND_KEYS["REMOVE"], {"id"})
        hero_id = require_id(args["id"])
        self.registry.remove(hero_id)
        dropped = [pid for pid, party in self.parties.items()
                   if hero_id in party.members]
        for party_id in dropped:
            del self.parties[party_id]
        self._record("remove")
        return [f"OK REMOVE id={hero_id} parties_dropped={len(dropped)}"]

    def evaluate(self, args):
        """Compute a party evaluation from current hero statistics."""
        check_keys(args, COMMAND_KEYS["EVAL"], COMMAND_KEYS["EVAL"])
        party_id = require_id(args["party"])
        party = self.parties.get(party_id)
        if party is None:
            raise DomainError("ERR NOT_FOUND")
        heroes = [self.registry.require(member) for member in party.members]
        result = score_components(heroes)
        return [f"EVAL party={party_id} score={result['score']} "
                f"size={len(heroes)} roles={result['coverage']} "
                f"power={result['avg_power']} synergy={result['avg_synergy']} "
                f"median={result['median']}"]

    def rollback(self, args):
        """Restore a prior snapshot and trim the journal timeline."""
        check_keys(args, COMMAND_KEYS["ROLLBACK"], COMMAND_KEYS["ROLLBACK"])
        target = decode_int(args["step"], 0, self.step)
        try:
            registry, parties = self.journal.restore(target)
        except ValueError:
            raise DomainError("ERR BOUNDS")
        self.registry = registry
        self.parties = parties
        return [f"OK ROLLBACK step={target} heroes={registry.size()} "
                f"parties={len(parties)}"]
