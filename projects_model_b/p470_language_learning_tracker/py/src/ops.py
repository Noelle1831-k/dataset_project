"""Stateful learner operations and milestone policies."""
from domain import Learner, PAUSED, clone_learner, crossing_alert, valid_status
from lexer import is_name


def register(registry, journal, learner_id, name, target):
    """Create a learner or report a duplicate."""
    if registry.contains(learner_id):
        return ["ERR DUPLICATE"]
    learner = Learner(learner_id=learner_id, name=name, target=target)
    registry.add(learner)
    journal.record("REGISTER", learner_id, None)
    return ["OK REGISTER id=" + learner_id]


def log_session(registry, journal, learner_id, minutes, vocab, grammar):
    """Apply one study session and emit milestone alerts."""
    learner = registry.get(learner_id)
    if learner is None:
        return ["ERR NOT_FOUND"]
    if learner.status == PAUSED:
        return ["ERR PAUSED"]
    before = clone_learner(learner)
    learner.sessions += 1
    learner.minutes += minutes
    learner.vocab += vocab
    learner.grammar += grammar
    journal.record("LOG", learner_id, before)
    line = "OK LOG id=%s sessions=%d minutes=%d vocab=%d grammar=%d" % (
        learner_id, learner.sessions, learner.minutes, learner.vocab, learner.grammar)
    alert = crossing_alert(before, learner)
    if alert is not None:
        line += "\nALERT id=%s code=%s" % (learner_id, alert)
    return [line]


def update(registry, journal, learner_id, field, value):
    """Update a mutable profile field with validation."""
    learner = registry.get(learner_id)
    if learner is None:
        return ["ERR NOT_FOUND"]
    before = clone_learner(learner)
    if field == "name":
        if not is_name(value):
            return ["ERR BAD_ARG"]
        learner.name = value
    elif field == "target":
        if not value.isdigit() or not 1 <= int(value) <= 10000:
            return ["ERR BAD_ARG"]
        learner.target = int(value)
    elif field == "status":
        if not valid_status(value):
            return ["ERR BAD_ARG"]
        learner.status = value
    else:
        return ["ERR BAD_ARG"]
    journal.record("UPDATE", learner_id, before)
    return ["OK UPDATE id=%s field=%s value=%s" % (learner_id, field, value)]


def remove(registry, journal, learner_id):
    """Remove a learner while retaining its pre-delete snapshot."""
    before = registry.snapshot(learner_id)
    if before is None:
        return ["ERR NOT_FOUND"]
    registry.remove(learner_id)
    journal.record("REMOVE", learner_id, before)
    return ["OK REMOVE id=" + learner_id]
