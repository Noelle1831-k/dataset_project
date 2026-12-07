"""Create, update, delete and simulate lab experiments with validation."""

import parser
import history
from store import Item


def add(store, args):
    """Register a new experiment."""
    if len(args) != 4:
        return ["ERR ARG"]
    ident, field_text, cost_text, quality_text = args
    if not parser.valid_id(ident):
        return ["ERR ARG"]
    field = parser.field_index(field_text)
    if field < 0:
        return ["ERR FIELD"]
    cost = parser.parse_bounded(cost_text, 0, 100000)
    quality = parser.parse_bounded(quality_text, 0, 100)
    if cost is None or quality is None:
        return ["ERR RANGE"]
    if store.get(ident) is not None:
        return ["ERR EXISTS"]
    history.record(store, "ADD", ident)
    store.add(Item(ident, field, cost, quality))
    return ["OK ADD " + ident]


def update(store, args):
    """Change an existing experiment's budget and quality."""
    if len(args) != 3:
        return ["ERR ARG"]
    ident, cost_text, quality_text = args
    if not parser.valid_id(ident):
        return ["ERR ARG"]
    cost = parser.parse_bounded(cost_text, 0, 100000)
    quality = parser.parse_bounded(quality_text, 0, 100)
    if cost is None or quality is None:
        return ["ERR RANGE"]
    item = store.get(ident)
    if item is None:
        return ["ERR NOTFOUND"]
    history.record(store, "SET", ident, item.cost, item.quality)
    item.cost = cost
    item.quality = quality
    return ["OK SET " + ident]


def delete(store, args):
    """Delete an experiment while retaining a reversible snapshot."""
    if len(args) != 1:
        return ["ERR ARG"]
    ident = args[0]
    if not parser.valid_id(ident):
        return ["ERR ARG"]
    item = store.get(ident)
    if item is None:
        return ["ERR NOTFOUND"]
    history.record(store, "DEL", ident, item.cost, item.quality,
                   item.runs, item.last, item.field)
    store.remove(ident)
    return ["OK DEL " + ident]


def run(store, args):
    """Simulate a batch and update the experiment's run statistics."""
    if len(args) != 2:
        return ["ERR ARG"]
    ident, sample_text = args
    if not parser.valid_id(ident):
        return ["ERR ARG"]
    samples = parser.parse_bounded(sample_text, 1, 1000)
    if samples is None:
        return ["ERR RANGE"]
    item = store.get(ident)
    if item is None:
        return ["ERR NOTFOUND"]
    history.record(store, "RUN", ident, item.cost, item.quality, item.runs, item.last)
    value = (item.quality * 1000) // (item.cost + 10) + samples
    item.runs += 1
    item.last = value
    return ["RESULT " + ident + " " + str(value)]
