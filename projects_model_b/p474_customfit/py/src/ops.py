"""Stateful command operations and policy enforcement."""

from domain import Plan, Session, User, eligible_exercises, seed_of
from journal import JournalLog
from lexer import read_choice, read_int, valid_id
from registry import Repository
import metrics
import search

PROFILE_FIELDS = ("level", "goal", "days", "minutes", "equipment", "adherence")


def _keys(args, required, optional=()):
    allowed = set(required) | set(optional)
    if any(key not in allowed for key in args):
        return "FIELD"
    if any(key not in args for key in required):
        return "VALUE"
    return ""


def _profile_values(args):
    level, err = read_int(args.get("level"), 1, 5)
    if err:
        return None, err
    minutes, err = read_int(args.get("minutes"), 20, 120)
    if err:
        return None, err
    days, err = read_int(args.get("days"), 2, 7)
    if err:
        return None, err
    goal, err = read_choice(args.get("goal"), ("strength", "endurance", "weight_loss", "mobility"))
    if err:
        return None, err
    equipment, err = read_choice(args.get("equipment"), ("bodyweight", "basic", "gym"))
    if err:
        return None, err
    return {
        "level": level,
        "goal": goal,
        "days": days,
        "minutes": minutes,
        "equipment": equipment,
    }, ""


def _plan_sessions(user, plan_id):
    pool = eligible_exercises(user.goal, user.level, user.equipment)
    if not pool:
        return None
    count = min(4, 2 + (1 if user.minutes >= 60 else 0) + (1 if user.level >= 4 else 0))
    seed = seed_of(user.user_id)
    sessions = []
    for day in range(1, user.days + 1):
        chosen = []
        for slot in range(count):
            index = (seed + 3 * day + 5 * slot) % len(pool)
            hops = 0
            while hops < len(pool) and any(item.code == pool[index].code for item in chosen):
                index = (index + 1) % len(pool)
                hops += 1
            chosen.append(pool[index])
        load = sum(ex.load for ex in chosen) + user.minutes // 10
        routine = "+".join(ex.code for ex in chosen)
        sessions.append({"day": day, "minutes": user.minutes,
                         "load": load, "routine": routine})
    return sessions


class OperationEngine:
    """Mutating commands plus query delegation."""

    def __init__(self):
        self.repo = Repository()
        self.journal = JournalLog()

    def execute(self, command, args):
        if command == "REGISTER":
            return self._register(args)
        if command == "UPDATE":
            return self._update(args)
        if command == "REMOVE":
            return self._remove(args)
        if command == "GENERATE":
            return self._generate(args)
        if command == "FILTER":
            return search.filter_users(self.repo, args)
        if command == "LEADERBOARD":
            return search.leaderboard(self.repo, args)
        if command == "REPORT":
            return metrics.report_user(self.repo, args)
        if command == "ROLLBACK":
            return self._rollback(args)
        return ["ERR UNKNOWN"]

    def _register(self, args):
        code = _keys(args, ("user", "level", "goal", "days", "minutes", "equipment"), ("adherence",))
        if code:
            return ["ERR " + code]
        user_id = args.get("user")
        if not valid_id(user_id):
            return ["ERR VALUE"]
        values, err = _profile_values(args)
        if err:
            return ["ERR " + err]
        adherence, err = read_int(args.get("adherence", "0"), 0, 100)
        if err:
            return ["ERR " + err]
        if self.repo.has(user_id):
            return ["ERR EXISTS"]
        self.journal.record(self.repo, "register")
        user = User(user_id, values["level"], values["goal"], values["days"],
                    values["minutes"], values["equipment"], adherence)
        self.repo.add(user)
        return ["OK REGISTERED " + user_id]

    def _update(self, args):
        code = _keys(args, ("user",), PROFILE_FIELDS)
        if code:
            return ["ERR " + code]
        if len(args) < 2:
            return ["ERR VALUE"]
        user_id = args.get("user")
        if not valid_id(user_id):
            return ["ERR VALUE"]
        user = self.repo.get(user_id)
        if user is None:
            return ["ERR NOT_FOUND"]
        parsed = {}
        for field in PROFILE_FIELDS:
            if field not in args:
                continue
            if field == "level":
                parsed[field], err = read_int(args[field], 1, 5)
            elif field == "days":
                parsed[field], err = read_int(args[field], 2, 7)
            elif field == "minutes":
                parsed[field], err = read_int(args[field], 20, 120)
            elif field == "adherence":
                parsed[field], err = read_int(args[field], 0, 100)
            elif field == "goal":
                parsed[field], err = read_choice(args[field], ("strength", "endurance", "weight_loss", "mobility"))
            else:
                parsed[field], err = read_choice(args[field], ("bodyweight", "basic", "gym"))
            if err:
                return ["ERR " + err]
        self.journal.record(self.repo, "update")
        profile_changed = False
        for field, value in parsed.items():
            setattr(user, field, value)
            if field != "adherence":
                profile_changed = True
        if profile_changed:
            user.revision += 1
        return ["OK UPDATED %s fields=%d" % (user_id, len(parsed))]

    def _remove(self, args):
        code = _keys(args, ("user",))
        if code:
            return ["ERR " + code]
        user_id = args.get("user")
        if not valid_id(user_id):
            return ["ERR VALUE"]
        if not self.repo.has(user_id):
            return ["ERR NOT_FOUND"]
        self.journal.record(self.repo, "remove")
        self.repo.remove(user_id)
        return ["OK REMOVED " + user_id]

    def _generate(self, args):
        code = _keys(args, ("user",))
        if code:
            return ["ERR " + code]
        user_id = args.get("user")
        if not valid_id(user_id):
            return ["ERR VALUE"]
        user = self.repo.get(user_id)
        if user is None:
            return ["ERR NOT_FOUND"]
        plan_id = "P%04d" % self.repo.next_plan
        sessions = _plan_sessions(user, plan_id)
        if sessions is None:
            return ["ERR EMPTY"]
        self.journal.record(self.repo, "generate")
        self.repo.next_plan += 1
        plan = Plan(plan_id, user.revision)
        plan.sessions = [Session(item["day"], item["minutes"],
                                 item["load"], item["routine"]) for item in sessions]
        plan.rest_days = 7 - user.days
        plan.weekly_minutes = user.minutes * user.days
        plan.total_load = sum(item["load"] for item in sessions)
        user.plan = plan
        lines = ["OK PLAN %s user=%s sessions=%d rest=%d weekly=%d load=%d" %
                 (plan_id, user_id, len(sessions), plan.rest_days,
                  plan.weekly_minutes, plan.total_load)]
        for session in plan.sessions:
            lines.append("DAY %d min=%d load=%d %s" %
                         (session.day, session.minutes, session.load, session.routine))
        return lines

    def _rollback(self, args):
        code = _keys(args, (), ("steps",))
        if code:
            return ["ERR " + code]
        steps, err = read_int(args.get("steps", "1"), 1, 20)
        if err:
            return ["ERR " + err]
        applied = self.journal.rollback(self.repo, steps)
        if applied is None:
            return ["ERR RANGE"]
        return ["OK ROLLBACK steps=%d users=%d" % (applied, self.repo.count())]
