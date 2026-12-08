"""Indexed repository for scale entities and aggregate membership counters."""
from typing import Dict, List, Optional

from domain import ScaleEntity, validate_entity
from lexer import CommandError


class Registry:
    """Store entities by ID and maintain a scale-name membership index."""

    def __init__(self) -> None:
        self._items: Dict[str, ScaleEntity] = {}
        self._scales: Dict[str, set] = {}

    def _link(self, entity: ScaleEntity) -> None:
        self._scales.setdefault(entity.scale, set()).add(entity.id)

    def _unlink(self, entity: ScaleEntity) -> None:
        members = self._scales.get(entity.scale)
        if members is not None:
            members.discard(entity.id)
            if not members:
                del self._scales[entity.scale]

    def add(self, entity: ScaleEntity) -> None:
        """Insert a fresh entity or report its duplicate ID."""
        if not validate_entity(entity):
            raise CommandError("ARG")
        if entity.id in self._items:
            raise CommandError("DUPLICATE")
        self._items[entity.id] = entity
        self._link(entity)

    def replace(self, entity: ScaleEntity) -> None:
        """Replace an existing entity while keeping indexes coherent."""
        prior = self._items.get(entity.id)
        if prior is None:
            raise CommandError("NOT_FOUND")
        if not validate_entity(entity):
            raise CommandError("ARG")
        self._unlink(prior)
        self._items[entity.id] = entity
        self._link(entity)

    def remove(self, entity_id: str) -> ScaleEntity:
        """Delete and return one entity."""
        entity = self._items.get(entity_id)
        if entity is None:
            raise CommandError("NOT_FOUND")
        del self._items[entity_id]
        self._unlink(entity)
        return entity

    def get(self, entity_id: str) -> Optional[ScaleEntity]:
        """Return an entity or None."""
        return self._items.get(entity_id)

    def require(self, entity_id: str) -> ScaleEntity:
        """Return an entity or raise a protocol error."""
        entity = self._items.get(entity_id)
        if entity is None:
            raise CommandError("NOT_FOUND")
        return entity

    def all_entities(self) -> List[ScaleEntity]:
        """Return entities in canonical ID order."""
        return [self._items[key] for key in sorted(self._items)]

    def by_scale(self, scale: Optional[str] = None) -> List[ScaleEntity]:
        """Use the name index when possible, returning canonical ID order."""
        if scale is None:
            return self.all_entities()
        members = self._scales.get(scale, set())
        return [self._items[key] for key in sorted(members)]

    def count(self) -> int:
        """Number of registered entities."""
        return len(self._items)

    def scale_counts(self) -> Dict[str, int]:
        """Counting rollup used by report statistics."""
        return {name: len(ids) for name, ids in sorted(self._scales.items())}

    def snapshot(self) -> Dict[str, ScaleEntity]:
        """Return a shallow immutable-entity snapshot for the journal."""
        return dict(self._items)

    def restore(self, snapshot: Dict[str, ScaleEntity]) -> None:
        """Replace current state and rebuild all membership indexes."""
        self._items = dict(snapshot)
        self._scales = {}
        for entity in self._items.values():
            self._link(entity)
