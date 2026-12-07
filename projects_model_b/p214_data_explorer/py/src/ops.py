"""Stateful operations, validation policy, and magnitude alerts."""

from lexer import (
    MAX_STEPS,
    parse_int,
    render_err,
    trunc_div,
    valid_id,
    valid_name,
)
from domain import alert_for, build_observation


class OperationEngine:
    """Applies mutating commands against one repository and journal."""

    __slots__ = ("repo", "journal")

    def __init__(self, repo, journal):
        self.repo = repo
        self.journal = journal

    def register(self, args):
        """REGISTER <id> <name>."""
        if len(args) != 2:
            return [render_err("ARGS")]
        dataset_id, name = args
        if not valid_id(dataset_id):
            return [render_err("ID")]
        if not valid_name(name):
            return [render_err("NAME")]
        if self.repo.get(dataset_id) is not None:
            return [render_err("DUP_ID")]
        if not self.repo.create(dataset_id, name):
            return [render_err("LIMIT")]
        self.journal.record("register", (dataset_id,))
        return ["OK REGISTER %s %d" % (dataset_id, self.repo.dataset_count())]

    def append(self, args):
        """APPEND <id> <key> <value> <tag>."""
        if len(args) != 4:
            return [render_err("ARGS")]
        dataset_id, key, raw_value, tag = args
        invalid = self._validate_observation(dataset_id, key, raw_value, tag)
        if invalid is not None:
            return [invalid]
        dataset = self.repo.get(dataset_id)
        if dataset is None:
            return [render_err("NO_DATASET")]
        if dataset.get(key) is not None:
            return [render_err("DUP_KEY")]
        value = parse_int(raw_value)
        obs = build_observation(key, value, tag)
        if not dataset.put(obs):
            return [render_err("LIMIT")]
        self.journal.record("append", (dataset_id, key))
        lines = ["OK APPEND %s %s %d" % (dataset_id, key, dataset.count())]
        if alert_for(value):
            lines.append("ALERT MAGNITUDE %s %s" % (dataset_id, key))
        return lines

    def update(self, args):
        """UPDATE <id> <key> <value> <tag>."""
        if len(args) != 4:
            return [render_err("ARGS")]
        dataset_id, key, raw_value, tag = args
        invalid = self._validate_observation(dataset_id, key, raw_value, tag)
        if invalid is not None:
            return [invalid]
        dataset = self.repo.get(dataset_id)
        if dataset is None:
            return [render_err("NO_DATASET")]
        obs = dataset.get(key)
        if obs is None:
            return [render_err("NO_KEY")]
        value = parse_int(raw_value)
        self.journal.record("update", (dataset_id, key, obs.value, obs.tag))
        obs.value = value
        obs.tag = tag
        lines = ["OK UPDATE %s %s %d" % (dataset_id, key, dataset.count())]
        if alert_for(value):
            lines.append("ALERT MAGNITUDE %s %s" % (dataset_id, key))
        return lines

    def remove(self, args):
        """REMOVE <id> <key>."""
        if len(args) != 2:
            return [render_err("ARGS")]
        dataset_id, key = args
        if not valid_id(dataset_id):
            return [render_err("ID")]
        if not valid_id(key):
            return [render_err("KEY")]
        dataset = self.repo.get(dataset_id)
        if dataset is None:
            return [render_err("NO_DATASET")]
        obs = dataset.discard(key)
        if obs is None:
            return [render_err("NO_KEY")]
        self.journal.record("remove", (dataset_id, key, obs.value, obs.tag))
        return ["OK REMOVE %s %s %d" % (dataset_id, key, dataset.count())]

    def rollback(self, args):
        """ROLLBACK <steps>, replaying journal undos in reverse order."""
        if len(args) != 1:
            return [render_err("ARGS")]
        raw_steps = args[0]
        if not raw_steps or any(ch < "0" or ch > "9" for ch in raw_steps):
            return [render_err("NUMBER")]
        if len(raw_steps) > 5:
            return [render_err("RANGE")]
        steps = int(raw_steps)
        if steps < 1 or steps > MAX_STEPS:
            return [render_err("RANGE")]
        applied = 0
        while applied < steps and self.journal.size() > 0:
            entry = self.journal.pop_last()
            if self.journal.apply_undo(entry, self.repo):
                applied += 1
            else:
                break
        return ["OK ROLLBACK %d" % applied]

    def _validate_observation(self, dataset_id, key, raw_value, tag):
        """Shared field validation returning an error line or None."""
        if not valid_id(dataset_id):
            return render_err("ID")
        if not valid_id(key):
            return render_err("KEY")
        if not valid_id(tag):
            return render_err("TAG")
        if parse_int(raw_value) is None:
            return render_err("NUMBER")
        return None
