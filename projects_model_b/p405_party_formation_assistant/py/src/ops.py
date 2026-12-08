"""Stateful domain operations, scoring policy and alert thresholds."""

from domain import MAX_CHARS, MAX_PARTIES, build_character, build_party, stat_in_range, tier_in_range
from lexer import check_keys, int_arg, role_arg, valid_id

ALERT_POWER_FLOOR = 300
ALERT_ROLE_FLOOR = 3
SYNERGY_BAND = 200
HARMONY_WEIGHT = 40
ROLE_WEIGHT = 150
POWER_WEIGHT = 2


def err(code, detail):
    return {"ok": False, "line": "ERR %s %s" % (code, detail)}


def ok(line):
    return {"ok": True, "line": line}


def score_party(repo, party, members):
    """Compute all integer composition metrics for one party."""
    n = len(members)
    total_power = 0
    total_sync = 0
    for ch in members:
        total_power += ch.power
        total_sync += ch.synergy
    avg_power = total_power // n
    avg_sync = total_sync // n
    roles = len({ch.role for ch in members})
    harmony = 0
    for i in range(n):
        for j in range(i + 1, n):
            if abs(members[i].synergy - members[j].synergy) <= SYNERGY_BAND:
                harmony += 1
    score = avg_power * POWER_WEIGHT + avg_sync + roles * ROLE_WEIGHT + harmony * HARMONY_WEIGHT
    return {
        "pid": party.pid,
        "score": score,
        "avg_power": avg_power,
        "avg_sync": avg_sync,
        "roles": roles,
        "harmony": harmony,
        "members": n,
    }


def alerts_for(metrics):
    """Threshold policy: ordered alert tags, or NONE."""
    tags = []
    if metrics["avg_power"] < ALERT_POWER_FLOOR:
        tags.append("LOW_POWER")
    if metrics["roles"] < ALERT_ROLE_FLOOR:
        tags.append("ROLE_IMBALANCE")
    if metrics["harmony"] == 0 and metrics["members"] >= 2:
        tags.append("NO_SYNERGY")
    if not tags:
        return "NONE"
    return "+".join(tags)


def render_eval(metrics):
    """Canonical single-line EVAL payload."""
    return (
        "OK EVAL pid=%s score=%d avg_power=%d avg_sync=%d roles=%d harmony=%d members=%d alerts=%s"
        % (
            metrics["pid"],
            metrics["score"],
            metrics["avg_power"],
            metrics["avg_sync"],
            metrics["roles"],
            metrics["harmony"],
            metrics["members"],
            alerts_for(metrics),
        )
    )


class OperationEngine:
    """Mutating command handlers; every success journals a snapshot first."""

    def __init__(self, repo, journal):
        self.repo = repo
        self.journal = journal

    def register(self, args):
        allowed, extra = check_keys(args, ("cid", "role", "power", "synergy", "tier"))
        if not allowed:
            return err("SYNTAX", "key=%s" % extra)
        cid = args.get("cid")
        if cid is None or not valid_id(cid):
            return err("BAD_ARG", "cid")
        good, role = role_arg(args)
        if not good:
            return err("BAD_ARG", "role")
        good, power = int_arg(args, "power")
        if not good or not stat_in_range(power):
            return err("BAD_ARG", "power")
        good, synergy = int_arg(args, "synergy")
        if not good or not stat_in_range(synergy):
            return err("BAD_ARG", "synergy")
        good, tier = int_arg(args, "tier")
        if not good or not tier_in_range(tier):
            return err("BAD_ARG", "tier")
        if self.repo.find_char(cid) is not None:
            return err("DUP_ID", "cid=%s" % cid)
        if len(self.repo.chars) >= MAX_CHARS and self.repo.slot_for(cid) < 0:
            return err("FULL", "roster")
        char = build_character(cid, role, power, synergy, tier)
        if char is None:
            return err("BAD_ARG", "record")
        self.journal.record(self.repo)
        self.repo.add_char(char)
        return ok("OK REGISTER cid=%s role=%s total=%d" % (cid, role, self.repo.count_chars()))

    def update(self, args):
        allowed, extra = check_keys(args, ("cid", "field", "value"))
        if not allowed:
            return err("SYNTAX", "key=%s" % extra)
        cid = args.get("cid")
        if cid is None or not valid_id(cid):
            return err("BAD_ARG", "cid")
        field = args.get("field")
        if field not in ("power", "synergy", "tier"):
            return err("BAD_FIELD", "field=%s" % (field if field else "-"))
        good, value = int_arg(args, "value")
        if not good:
            return err("BAD_ARG", "value")
        if field == "tier":
            if not tier_in_range(value):
                return err("BAD_ARG", "tier_range")
        elif not stat_in_range(value):
            return err("BAD_ARG", "%s_range" % field)
        char = self.repo.find_char(cid)
        if char is None:
            return err("NOT_FOUND", "cid=%s" % cid)
        self.journal.record(self.repo)
        setattr(char, field, value)
        return ok("OK UPDATE cid=%s field=%s value=%d" % (cid, field, value))

    def remove(self, args):
        allowed, extra = check_keys(args, ("cid",))
        if not allowed:
            return err("SYNTAX", "key=%s" % extra)
        cid = args.get("cid")
        if cid is None or not valid_id(cid):
            return err("BAD_ARG", "cid")
        if self.repo.find_char(cid) is None:
            return err("NOT_FOUND", "cid=%s" % cid)
        self.journal.record(self.repo)
        touched = self.repo.drop_char(cid)
        return ok(
            "OK REMOVE cid=%s parties_touched=%d total=%d" % (cid, touched, self.repo.count_chars())
        )

    def form(self, args):
        allowed, extra = check_keys(args, ("pid", "members"))
        if not allowed:
            return err("SYNTAX", "key=%s" % extra)
        pid = args.get("pid")
        if pid is None or not valid_id(pid):
            return err("BAD_ARG", "pid")
        blob = args.get("members")
        if blob is None or blob == "":
            return err("BAD_ARG", "members")
        members = blob.split(",")
        for cid in members:
            if not valid_id(cid):
                return err("BAD_ARG", "member=%s" % cid)
        if len(members) < 1 or len(members) > 5:
            return err("RANGE", "members=%d" % len(members))
        seen = set()
        for cid in members:
            if cid in seen:
                return err("DUP_MEMBER", "cid=%s" % cid)
            if self.repo.find_char(cid) is None:
                return err("BAD_MEMBER", "cid=%s" % cid)
            seen.add(cid)
        if self.repo.find_party(pid) is not None:
            return err("DUP_PARTY", "pid=%s" % pid)
        if len(self.repo.parties) >= MAX_PARTIES:
            return err("FULL", "parties")
        party = build_party(pid, members)
        if party is None:
            return err("BAD_ARG", "party")
        self.journal.record(self.repo)
        self.repo.add_party(party)
        return ok("OK FORM pid=%s members=%d" % (pid, len(members)))
