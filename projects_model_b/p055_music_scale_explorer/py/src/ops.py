"""Stateful command operations, policy checks, and output orchestration."""

from domain import DEFAULT_RATING, MAX_RATING, changed_scale, make_scale
from journal import Journal, JournalError
from lexer import (
    ParseError,
    decode_enum,
    decode_fields,
    decode_flag,
    decode_id,
    decode_int,
    decode_name,
    decode_pattern,
)
from metrics import evaluate_metrics, render_filter_row, render_report, render_scale
from registry import Registry, RegistryError
from search import SORT_FIELDS, filter_scales


DEFINE_KEYS = {"id", "name", "root", "pattern", "rating"}
UPDATE_KEYS = {"id", "name", "root", "pattern", "rating"}
FILTER_KEYS = {
    "root",
    "min_deg",
    "max_deg",
    "min_rating",
    "max_rating",
    "sort",
    "desc",
    "limit",
}


def require(fields, names):
    """Require every named field, otherwise reject the argument set."""
    for name in names:
        if name not in fields:
            raise ParseError("ARG")


class OperationEngine:
    """Routes validated commands into the registry and journal."""

    def __init__(self):
        self.registry = Registry()
        self.journal = Journal(self.registry)

    def execute(self, command, tokens):
        """Execute one command and return output lines, never raising."""
        handlers = {
            "DEFINE": self._define,
            "UPDATE": self._update,
            "REMOVE": self._remove,
            "INSPECT": self._inspect,
            "FILTER": self._filter,
            "REPORT": self._report,
            "ROLLBACK": self._rollback,
        }
        handler = handlers.get(command)
        if handler is None:
            return ["ERR CMD"]
        try:
            return handler(tokens)
        except ParseError as error:
            return ["ERR " + error.code]
        except RegistryError as error:
            return ["ERR " + error.code]
        except JournalError as error:
            return ["ERR " + error.code]

    def _commit(self):
        """Advance revision and append a post-mutation snapshot."""
        self.registry.revision += 1
        self.journal.capture(self.registry)

    def _define(self, tokens):
        fields = decode_fields(tokens, DEFINE_KEYS)
        require(fields, ("id", "name", "root", "pattern"))
        scale = make_scale(
            {
                "id": decode_id(fields["id"]),
                "name": decode_name(fields["name"]),
                "root": decode_int(fields["root"], 0, 11),
                "rating": decode_int(
                    fields.get("rating", str(DEFAULT_RATING)), 0, MAX_RATING
                ),
                "pattern": decode_pattern(fields["pattern"]),
            }
        )
        self.registry.add(scale)
        self._commit()
        return [
            "OK DEFINE id={0} rev={1} count={2}".format(
                scale.scale_id, self.registry.revision, self.registry.count()
            )
        ]

    def _update(self, tokens):
        fields = decode_fields(tokens, UPDATE_KEYS)
        require(fields, ("id",))
        scale_id = decode_id(fields["id"])
        current = self.registry.get(scale_id)
        if current is None:
            raise RegistryError("NOT_FOUND")
        updates = {}
        if "name" in fields:
            updates["name"] = decode_name(fields["name"])
        if "root" in fields:
            updates["root"] = decode_int(fields["root"], 0, 11)
        if "pattern" in fields:
            updates["pattern"] = decode_pattern(fields["pattern"])
        if "rating" in fields:
            updates["rating"] = decode_int(fields["rating"], 0, MAX_RATING)
        if not updates:
            raise ParseError("ARG")
        self.registry.replace(changed_scale(current, updates))
        self._commit()
        return [
            "OK UPDATE id={0} rev={1}".format(scale_id, self.registry.revision)
        ]

    def _remove(self, tokens):
        fields = decode_fields(tokens, {"id"})
        require(fields, ("id",))
        scale_id = decode_id(fields["id"])
        self.registry.remove(scale_id)
        self._commit()
        return [
            "OK REMOVE id={0} rev={1} count={2}".format(
                scale_id, self.registry.revision, self.registry.count()
            )
        ]

    def _inspect(self, tokens):
        fields = decode_fields(tokens, {"id"})
        require(fields, ("id",))
        scale = self.registry.get(decode_id(fields["id"]))
        if scale is None:
            raise RegistryError("NOT_FOUND")
        return [render_scale(scale)]

    def _filter(self, tokens):
        fields = decode_fields(tokens, FILTER_KEYS)
        criteria = {
            "root": None,
            "min_deg": 0,
            "max_deg": 12,
            "min_rating": 0,
            "max_rating": MAX_RATING,
        }
        if "root" in fields:
            criteria["root"] = decode_int(fields["root"], 0, 11)
        if "min_deg" in fields:
            criteria["min_deg"] = decode_int(fields["min_deg"], 0, 12)
        if "max_deg" in fields:
            criteria["max_deg"] = decode_int(fields["max_deg"], 0, 12)
        if "min_rating" in fields:
            criteria["min_rating"] = decode_int(fields["min_rating"], 0, MAX_RATING)
        if "max_rating" in fields:
            criteria["max_rating"] = decode_int(fields["max_rating"], 0, MAX_RATING)
        if criteria["min_deg"] > criteria["max_deg"]:
            raise ParseError("RANGE")
        if criteria["min_rating"] > criteria["max_rating"]:
            raise ParseError("RANGE")
        sort_field = decode_enum(fields.get("sort", "id"), SORT_FIELDS)
        descending = decode_flag(fields.get("desc", "0")) == 1
        limit = decode_int(fields.get("limit", "0"), 0, 64)
        matched, rows = filter_scales(
            self.registry, criteria, sort_field, descending, limit
        )
        lines = [
            "OK FILTER matched={0} returned={1}".format(matched, len(rows))
        ]
        lines.extend(render_filter_row(scale) for scale in rows)
        return lines

    def _report(self, tokens):
        if tokens:
            raise ParseError("ARG")
        values = evaluate_metrics(self.registry.all_scales())
        return [render_report(values)]

    def _rollback(self, tokens):
        fields = decode_fields(tokens, {"steps"})
        steps = decode_int(fields.get("steps", "1"), 1, 128)
        self.journal.rollback(self.registry, steps)
        return [
            "OK ROLLBACK steps={0} rev={1} count={2} history={3}".format(
                steps,
                self.registry.revision,
                self.registry.count(),
                self.journal.history(),
            )
        ]
