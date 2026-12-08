"""Thumbnail entities, invariant checks and deterministic scoring."""

from dataclasses import dataclass, replace

DIM_MIN = 64
DIM_MAX = 4096
STYLES = ("CLEAN", "BOLD", "VIVID")
FILTERS = ("NONE", "WARM", "COOL", "MONO")
DRAFT = "DRAFT"
READY = "READY"
HASH_MOD = 1000000007
STYLE_BONUS = {"CLEAN": 200, "BOLD": 500, "VIVID": 300}
FILTER_BONUS = {"NONE": 0, "WARM": 150, "COOL": 200, "MONO": 100}


@dataclass
class Entity:
    """One thumbnail project and its derived render statistics."""

    ident: str
    width: int
    height: int
    title: str
    style: str = "CLEAN"
    filter_name: str = "NONE"
    state: str = DRAFT
    revision: int = 1
    renders: int = 0
    score: int = 0
    checksum: int = 0


def build_entity(ident, width, height, title, style="CLEAN", filter_name="NONE"):
    """Build a fresh project after caller-level validation."""
    return Entity(ident, width, height, title, style, filter_name)


def clone_entity(entity):
    """Deep-copy a project for rollback snapshots."""
    return replace(entity)


def area_of(entity):
    """Return pixel area using integer multiplication."""
    return entity.width * entity.height


def score_for(width, height, title, style, filter_name):
    """Compute a 0..10000 integer render score."""
    area = width * height
    resolution = min(6000, area // 200)
    aspect = width * 10000 // height
    deviation = abs(aspect - 17778)
    aspect_points = max(0, 3000 - deviation // 2)
    title_points = min(1200, len(title) * 50)
    total = resolution + aspect_points + title_points
    total += STYLE_BONUS[style] + FILTER_BONUS[filter_name]
    return min(10000, total)


def checksum_for(entity):
    """Compute a stable polynomial checksum over project fields."""
    text = "|".join((entity.ident, str(entity.width), str(entity.height), entity.title,
                     entity.style, entity.filter_name))
    value = 17
    for ch in text:
        value = (value * 131 + ord(ch)) % HASH_MOD
    return (value * 131 + 23) % HASH_MOD


def apply_render(entity):
    """Mutate a project into READY with fresh score and checksum."""
    entity.score = score_for(entity.width, entity.height, entity.title,
                             entity.style, entity.filter_name)
    entity.checksum = checksum_for(entity)
    entity.state = READY
    entity.renders += 1
    return entity
