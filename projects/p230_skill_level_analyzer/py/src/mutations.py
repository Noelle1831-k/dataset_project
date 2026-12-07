"""State-changing catalog operations with transactional undo recording."""

from parser import CommandError, parse_bounded, parse_name, parse_positive
from store import Skill


def _guard_history(history):
    """Reject a mutation before it happens when the undo stack is full."""
    if history.is_full():
        raise CommandError("ERR CAP")


def create_skill(store, history, id_text, name_text, attr_text, complexity_text, progression_text):
    """Validate and insert one skill, recording the inverse operation."""
    skill_id = parse_positive(id_text)
    name = parse_name(name_text)
    attr = parse_bounded(attr_text, 1, 100)
    complexity = parse_bounded(complexity_text, 1, 100)
    progression = parse_bounded(progression_text, 1, 100)
    if store.has(skill_id):
        raise CommandError("ERR DUP")
    if store.count >= 1000:
        raise CommandError("ERR CAP")
    _guard_history(history)
    record = Skill(skill_id, name, attr, complexity, progression)
    store.insert(record)
    history.record_add(record)
    return record


def update_skill(store, history, id_text, attr_text, complexity_text, progression_text):
    """Replace three parameters and preserve the old snapshot for undo."""
    skill_id = parse_positive(id_text)
    attr = parse_bounded(attr_text, 1, 100)
    complexity = parse_bounded(complexity_text, 1, 100)
    progression = parse_bounded(progression_text, 1, 100)
    old = store.get(skill_id)
    if old is None:
        raise CommandError("ERR NOT_FOUND")
    _guard_history(history)
    fresh = Skill(skill_id, old.name, attr, complexity, progression)
    store.replace(fresh)
    history.record_update(old)
    return old, fresh


def delete_skill(store, history, id_text):
    """Remove a skill and remember enough state to restore it."""
    skill_id = parse_positive(id_text)
    old = store.get(skill_id)
    if old is None:
        raise CommandError("ERR NOT_FOUND")
    _guard_history(history)
    store.remove(skill_id)
    history.record_delete(old)
    return old
