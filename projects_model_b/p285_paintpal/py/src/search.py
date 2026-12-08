"""Predicate filtering, multi-key sorting, and top-K stroke selection."""

from domain import BLENDS, BRUSHES, SORTS
from lexer import decode_bounded, decode_choice, split_key_value


class StrokeSearch:
    """Executes bounded FILTER queries over repository values."""

    DEFAULT_OPTIONS = {
        "brush": None, "blend": None, "min": 0, "max": 10000,
        "sort": "opacity_desc", "limit": 10,
    }

    def _parse(self, args):
        if len(args) > 6:
            return None, "ERR BAD_SYNTAX"
        opts = dict(self.DEFAULT_OPTIONS)
        seen = set()
        for token in args:
            key, raw = split_key_value(token)
            if key is None:
                return None, "ERR BAD_SYNTAX"
            if key not in opts or key in seen:
                return None, "ERR BAD_KEY"
            seen.add(key)
            if key == "brush":
                value, err = decode_choice(raw, BRUSHES)
            elif key == "blend":
                value, err = decode_choice(raw, BLENDS)
            elif key == "sort":
                value, err = decode_choice(raw, SORTS)
            elif key == "limit":
                value, err = decode_bounded(raw, 0, 50)
            else:
                value, err = decode_bounded(raw, 0, 10000)
            if err:
                return None, err
            opts[key] = value
        if opts["min"] > opts["max"]:
            return None, "ERR BAD_VALUE"
        return opts, None

    @staticmethod
    def _order(mode):
        if mode == "size_asc":
            return lambda row: (row.size, row.ident)
        if mode == "id_asc":
            return lambda row: (row.ident,)
        if mode == "recent":
            return lambda row: (-row.sequence, row.ident)
        return lambda row: (-row.opacity, row.ident)

    def execute(self, args):
        opts, err = self._parse(args)
        if err:
            return [err]
        matched = [row for row in self._rows()
                   if (opts["brush"] is None or row.brush == opts["brush"])
                   and (opts["blend"] is None or row.blend == opts["blend"])
                   and opts["min"] <= row.opacity <= opts["max"]]
        matched.sort(key=self._order(opts["sort"]))
        shown = matched[:opts["limit"]]
        lines = ["FILTER matched=%d shown=%d" % (len(matched), len(shown))]
        for row in shown:
            lines.append("ROW id=%s brush=%s size=%d opacity=%d blend=%s"
                         % (row.ident, row.brush, row.size,
                            row.opacity, row.blend))
        return lines

    def _rows(self):
        return self.registry.values()

    def __init__(self, registry):
        self.registry = registry
