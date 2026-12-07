"""Domain entities and invariant-preserving builders."""

import lexer

KINDS = ("art", "music", "dance", "story")
STATUSES = ("active", "archived")


class Expression:
    def __init__(self, ident, title, kind, region, duration, score, status="active"):
        self.ident = ident
        self.title = title
        self.kind = kind
        self.region = region
        self.duration = duration
        self.score = score
        self.status = status

    def copy(self):
        return Expression(self.ident, self.title, self.kind, self.region,
                          self.duration, self.score, self.status)

    def record(self):
        return "id=%s kind=%s region=%s duration=%d score=%d status=%s title=%s" % (
            self.ident, self.kind, self.region, self.duration,
            self.score, self.status, self.title)


def make_expression(args):
    ident, err = lexer.read_text(args, "id", 24)
    if err:
        return None, err
    kind, err = lexer.read_text(args, "kind", 8)
    if err:
        return None, err
    if kind not in KINDS:
        return None, "ARG"
    region, err = lexer.read_text(args, "region", 16)
    if err:
        return None, err
    duration, err = lexer.to_int(args.get("duration"), 1, 600)
    if err:
        return None, err
    score, err = lexer.to_int(args.get("score"), 0, 10000)
    if err:
        return None, err
    title, err = lexer.read_text(args, "title", 32, False, "-")
    if err:
        return None, err
    return Expression(ident, title, kind, region, duration, score), None


def mutate_expression(expr, args):
    updates = {}
    if "score" in args:
        value, err = lexer.to_int(args["score"], 0, 10000)
        if err:
            return err
        updates["score"] = value
    if "duration" in args:
        value, err = lexer.to_int(args["duration"], 1, 600)
        if err:
            return err
        updates["duration"] = value
    if "status" in args:
        value, err = lexer.read_text(args, "status", 8)
        if err:
            return err
        if value not in STATUSES:
            return "ARG"
        updates["status"] = value
    if not updates:
        return "ARG"
    for key, value in updates.items():
        setattr(expr, key, value)
    return None
