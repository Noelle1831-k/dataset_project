"""Predicate filters, deterministic sorting and top-K selection."""
import domain
import lexer


class SearchService:
    SORT_KEYS = ("id", "kind", "src", "dst", "size", "priority", "status", "score")

    def __init__(self, registry):
        self.registry = registry

    def _parse(self, args):
        criterion = {}
        for token in args:
            key, value = lexer.split_assignment(token)
            if key is None:
                return "BAD_SYNTAX", None
            if key in ("kind", "src", "dst", "status"):
                if key == "kind":
                    decoded = lexer.decode_word(value, domain.KINDS)
                elif key == "status":
                    decoded = lexer.decode_word(value, domain.STATUSES)
                else:
                    decoded = lexer.decode_word(value, domain.FORMATS)
            elif key in ("min_size", "max_size"):
                decoded = lexer.decode_int(value, 0, 1000000)
            elif key == "min_score":
                decoded = lexer.decode_int(value, 0, 1000)
            elif key == "sort":
                decoded = value.lower() if value.lower() in self.SORT_KEYS else None
            elif key == "order":
                decoded = value.lower() if value.lower() in ("asc", "desc") else None
            elif key == "top":
                decoded = lexer.decode_int(value, 0, 100)
            else:
                return "BAD_FIELD", None
            if decoded is None:
                return "BAD_VALUE", None
            criterion[key] = decoded
        return "", criterion

    def run(self, args):
        code, criterion = self._parse(args)
        if code:
            return code, None
        chosen = []
        for record in self.registry.all_records():
            if "kind" in criterion and record["kind"] != criterion["kind"]:
                continue
            if "src" in criterion and record["src"] != criterion["src"]:
                continue
            if "dst" in criterion and record["dst"] != criterion["dst"]:
                continue
            if "status" in criterion and record["status"] != criterion["status"]:
                continue
            if "min_size" in criterion and record["size"] < criterion["min_size"]:
                continue
            if "max_size" in criterion and record["size"] > criterion["max_size"]:
                continue
            if "min_score" in criterion and record["score"] < criterion["min_score"]:
                continue
            chosen.append(record)
        key = criterion.get("sort", "id")
        descending = criterion.get("order", "asc") == "desc"
        chosen.sort(key=lambda item: item["id"])
        chosen.sort(key=lambda item: item[key], reverse=descending)
        limit = criterion.get("top", 100)
        chosen = chosen[:limit]
        return "", (chosen, len(chosen))
