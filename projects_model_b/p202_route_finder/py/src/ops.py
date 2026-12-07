"""Stateful command operations, policy validation and journal integration."""
import lexer
import domain
import search
import metrics
from registry import clone_road


class OperationEngine:
    """Apply validated commands to a repository and its mutation journal."""

    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal

    def add(self, args):
        if len(args) != 6:
            return ["ERR BAD_ARG"]
        rid, src, dst, ds, tr, q = args
        if not all(lexer.valid_name(x) for x in (rid, src, dst)):
            return ["ERR BAD_ID"]
        distance = lexer.parse_int(ds, 1, 100000)
        traffic = lexer.parse_int(tr, 0, 100)
        quality = lexer.parse_int(q, 0, 100)
        if distance is None or traffic is None or quality is None:
            return ["ERR BAD_ARG"]
        if self.repository.find(rid) is not None:
            return ["ERR DUP_ID"]
        road = domain.make_road(rid, src, dst, distance, traffic, quality)
        self.repository.insert(road)
        self.journal.record_add(road)
        return [f"OK ADDED {rid}"]

    def update(self, args):
        if len(args) < 2:
            return ["ERR BAD_ARG"]
        rid = args[0]
        if not lexer.valid_name(rid):
            return ["ERR BAD_ID"]
        current = self.repository.find(rid)
        if current is None:
            return ["ERR NOT_FOUND"]
        fields, error = lexer.decode_fields(args[1:], domain.ROAD_FIELDS)
        if error is not None:
            return [f"ERR {error}"]
        if not fields:
            return ["ERR BAD_ARG"]
        values = {}
        for field in domain.ROAD_FIELDS:
            if field not in fields:
                values[field] = getattr(current, field)
                continue
            low, high = domain.BOUNDS[field]
            value = lexer.parse_int(fields[field], low, high)
            if value is None:
                return ["ERR BAD_ARG"]
            values[field] = value
        old = clone_road(current)
        new = domain.make_road(rid, current.src, current.dst,
                               values["distance"], values["traffic"],
                               values["quality"])
        self.repository.replace(new)
        self.journal.record_update(old)
        return [f"OK UPDATED {rid} distance={new.distance} "
                f"traffic={new.traffic} quality={new.quality}"]

    def remove(self, args):
        if len(args) != 1:
            return ["ERR BAD_ARG"]
        rid = args[0]
        if not lexer.valid_name(rid):
            return ["ERR BAD_ID"]
        road = self.repository.find(rid)
        if road is None:
            return ["ERR NOT_FOUND"]
        self.repository.remove(rid)
        self.journal.record_remove(road)
        return [f"OK REMOVED {rid}"]

    def inspect(self, args):
        if len(args) != 1:
            return ["ERR BAD_ARG"]
        rid = args[0]
        if not lexer.valid_name(rid):
            return ["ERR BAD_ID"]
        road = self.repository.find(rid)
        if road is None:
            return ["ERR NOT_FOUND"]
        return [f"OK INSPECT {rid} from={road.src} to={road.dst} "
                f"distance={road.distance} traffic={road.traffic} "
                f"quality={road.quality}"]

    def route(self, args):
        if len(args) != 3:
            return ["ERR BAD_ARG"]
        src, dst, mode = args
        if not (lexer.valid_name(src) and lexer.valid_name(dst)):
            return ["ERR BAD_ID"]
        if mode not in domain.MODES:
            return ["ERR BAD_MODE"]
        result = search.find_route(self.repository, src, dst, mode)
        if result is None:
            return ["ERR NO_ROUTE"]
        return [f"OK ROUTE {src} {dst} {mode} cost={result['cost']} "
                f"distance={result['distance']} hops={result['hops']} "
                f"path={'>'.join(result['nodes'])}"]

    def filter(self, args):
        fields, error = lexer.decode_fields(
            args, ("from", "to", "min_quality", "max_traffic", "limit"))
        if error is not None:
            return [f"ERR {error}"]
        criteria = {"from_node": None, "to_node": None,
                    "min_quality": 0, "max_traffic": 100, "limit": 5}
        for key in ("from", "to"):
            if key in fields:
                if not lexer.valid_name(fields[key]):
                    return ["ERR BAD_ID"]
                criteria["from_node" if key == "from" else "to_node"] = fields[key]
        for key, low, high, target in (
                ("min_quality", 0, 100, "min_quality"),
                ("max_traffic", 0, 100, "max_traffic"),
                ("limit", 1, 50, "limit")):
            if key in fields:
                value = lexer.parse_int(fields[key], low, high)
                if value is None:
                    return ["ERR BAD_ARG"]
                criteria[target] = value
        rows = search.filter_roads(self.repository, criteria)
        lines = [f"OK FILTER count={len(rows)}"]
        for road in rows:
            lines.append("ROAD " + domain.render_road(road))
        return lines

    def leaderboard(self, args):
        if len(args) != 2:
            return ["ERR BAD_ARG"]
        mode, limit_text = args
        if mode not in domain.RANK_MODES:
            return ["ERR BAD_MODE"]
        limit = lexer.parse_int(limit_text, 1, 50)
        if limit is None:
            return ["ERR BAD_ARG"]
        ranked = search.leaderboard(self.repository, mode, limit)
        lines = [f"OK LEADERBOARD {mode} count={len(ranked)}"]
        for position, item in enumerate(ranked, 1):
            road = item["road"]
            lines.append(f"RANK {position} {road.rid} score={item['score']} "
                         f"quality={road.quality} traffic={road.traffic}")
        return lines

    def rollback(self, args):
        if len(args) != 1:
            return ["ERR BAD_ARG"]
        count = lexer.parse_int(args[0], 1, 1000)
        if count is None:
            return ["ERR BAD_ARG"]
        error, entries = self.journal.rewind(count)
        if error is not None:
            return [f"ERR {error}"]
        for kind, saved in entries:
            if kind == "add":
                self.repository.remove(saved.rid)
            elif kind == "remove":
                self.repository.insert(saved)
            else:
                self.repository.replace(saved)
        return [f"OK ROLLBACK {count} roads={len(self.repository)}"]

    def report(self, args):
        if args:
            return ["ERR BAD_ARG"]
        data = metrics.build_report(self.repository)
        return [metrics.render_report(data)]
