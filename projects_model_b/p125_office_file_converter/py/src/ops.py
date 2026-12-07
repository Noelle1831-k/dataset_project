"""Stateful conversion-job operations and validation."""
import domain
import lexer


class OperationEngine:
    def __init__(self, registry):
        self.registry = registry

    def register(self, args):
        if len(args) not in (5, 6):
            return "BAD_SYNTAX", None
        ident = lexer.decode_id(args[0])
        if ident is None:
            return "BAD_ID", None
        kind = lexer.decode_word(args[1], domain.KINDS)
        if kind is None:
            return "BAD_KIND", None
        src = lexer.decode_word(args[2], domain.KINDS[kind])
        dst = lexer.decode_word(args[3], domain.KINDS[kind])
        if src is None or dst is None:
            return "BAD_FORMAT", None
        size = lexer.decode_int(args[4], 1, 1000000)
        priority = lexer.decode_int(args[5], 0, 5) if len(args) == 6 else 0
        if size is None or priority is None:
            return "BAD_VALUE", None
        if self.registry.get(ident) is not None:
            return "DUPLICATE", None
        record = domain.build_record(ident, kind, src, dst, size, priority)
        self.registry.add(record)
        return "", record

    def update(self, args):
        if len(args) < 2:
            return "BAD_SYNTAX", None
        ident = lexer.decode_id(args[0])
        if ident is None:
            return "BAD_ID", None
        if self.registry.get(ident) is None:
            return "NOT_FOUND", None
        pending = {}
        for token in args[1:]:
            key, value = lexer.split_assignment(token)
            if key not in ("priority", "size", "dst", "status"):
                return "BAD_FIELD", None
            if key == "priority":
                decoded = lexer.decode_int(value, 0, 5)
            elif key == "size":
                decoded = lexer.decode_int(value, 1, 1000000)
            elif key == "dst":
                decoded = lexer.decode_word(value, domain.KINDS[self.registry.get(ident)["kind"]])
            else:
                decoded = lexer.decode_word(value, domain.STATUSES)
            if decoded is None:
                return "BAD_VALUE", None
            pending[key] = decoded
        self.registry.get(ident).update(pending)
        return "", {"id": ident, "changes": len(pending)}

    def remove(self, args):
        if len(args) != 1:
            return "BAD_SYNTAX", None
        ident = lexer.decode_id(args[0])
        if ident is None:
            return "BAD_ID", None
        if self.registry.remove(ident) is None:
            return "NOT_FOUND", None
        return "", {"id": ident}

    def convert(self, args):
        if len(args) not in (1, 2):
            return "BAD_SYNTAX", None
        ident = lexer.decode_id(args[0])
        if ident is None:
            return "BAD_ID", None
        profile = "balanced" if len(args) == 1 else lexer.decode_word(args[1], domain.PROFILES)
        if profile is None:
            return "BAD_VALUE", None
        record = self.registry.get(ident)
        if record is None:
            return "NOT_FOUND", None
        record["score"] = domain.compute_score(record["kind"], record["size"], profile)
        record["attempts"] += 1
        record["status"] = "converted"
        return "", {"id": ident, "score": record["score"]}
