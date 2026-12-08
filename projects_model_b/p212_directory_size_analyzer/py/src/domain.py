"""Domain entities, lifecycle constants and invariant-preserving builders."""

from dataclasses import dataclass

from lexer import (
    BYTES_MAX, DEPTH_MAX, FILES_MAX, ParseError,
    to_id, to_int, to_path, to_status, to_tier,
)

STATUS_ACTIVE = "active"
STATUS_ARCHIVED = "archived"
DEFAULT_TIER = "misc"
DEFAULT_STATUS = STATUS_ACTIVE
MAX_ENTITIES = 128


@dataclass
class Entity:
    ident: str
    path: str
    tier: str
    nbytes: int
    files: int
    depth: int
    status: str

    def clone(self):
        """Return an independent copy safe to mutate."""
        return Entity(self.ident, self.path, self.tier, self.nbytes,
                      self.files, self.depth, self.status)


def check_invariants(ent):
    """Assert every stored field stays inside its documented bounds."""
    ok = (1 <= len(ent.ident) <= 32 and ent.path.startswith("/")
          and 0 <= ent.nbytes <= BYTES_MAX
          and 0 <= ent.files <= FILES_MAX
          and 0 <= ent.depth <= DEPTH_MAX
          and ent.status in (STATUS_ACTIVE, STATUS_ARCHIVED))
    if not ok:
        raise ParseError("RANGE", "entity invariant")
    return True


def build_entity(pairs):
    """Build a new entity from decoded REGISTER arguments."""
    for key in ("id", "path", "bytes", "files"):
        if key not in pairs:
            raise ParseError("ARG_REQUIRED", "missing " + key)
    ent = Entity(
        ident=to_id(pairs["id"]),
        path=to_path(pairs["path"]),
        tier=to_tier(pairs.get("tier", DEFAULT_TIER)),
        nbytes=to_int(pairs["bytes"], "bytes", 0, BYTES_MAX),
        files=to_int(pairs["files"], "files", 0, FILES_MAX),
        depth=to_int(pairs.get("depth", "0"), "depth", 0, DEPTH_MAX),
        status=to_status(pairs.get("status", DEFAULT_STATUS)),
    )
    check_invariants(ent)
    return ent


def updated_entity(base, pairs):
    """Apply UPDATE arguments to a copy of an existing entity."""
    editable = {"bytes", "files", "depth", "tier", "status"}
    touched = [key for key in pairs if key != "id"]
    if not touched:
        raise ParseError("ARG_REQUIRED", "nothing to update")
    ent = base.clone()
    if "bytes" in pairs:
        ent.nbytes = to_int(pairs["bytes"], "bytes", 0, BYTES_MAX)
    if "files" in pairs:
        ent.files = to_int(pairs["files"], "files", 0, FILES_MAX)
    if "depth" in pairs:
        ent.depth = to_int(pairs["depth"], "depth", 0, DEPTH_MAX)
    if "tier" in pairs:
        ent.tier = to_tier(pairs["tier"])
    if "status" in pairs:
        ent.status = to_status(pairs["status"])
    check_invariants(ent)
    return ent


def share_bp(nbytes, total):
    """Integer basis points of total, floored, never negative."""
    if total <= 0:
        return 0
    return (nbytes * 10000) // total


def is_archived(ent):
    """Lifecycle predicate used by policy checks."""
    return ent.status == STATUS_ARCHIVED
