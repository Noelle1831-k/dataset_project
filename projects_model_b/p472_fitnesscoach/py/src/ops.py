"""Stateful domain operations: registration, edits, planning and logging."""
import domain
import lexer


class OperationEngine:
    """Mutating command handlers sharing a registry and a journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal
        self.step = 0

    def record(self, label):
        """Snapshot live state before the next accepted mutation."""
        self.step += 1
        self.journal.push(self.registry.clone(), label, self.step)

    def register(self, pairs):
        client = domain.build_client(pairs)
        if client["id"] in self.registry.clients:
            raise lexer.CliError("DUP")
        self.record("REGISTER")
        self.registry.clients[client["id"]] = client
        return [f"OK REGISTER id={client['id']} goal={client['goal']} "
                f"users={self.registry.client_count()}"]

    def add_exercise(self, pairs):
        exercise = domain.build_exercise(pairs)
        if exercise["id"] in self.registry.exercises:
            raise lexer.CliError("DUP")
        self.record("ADDEX")
        self.registry.exercises[exercise["id"]] = exercise
        return [f"OK ADDEX id={exercise['id']} count={self.registry.exercise_count()}"]

    def remove_exercise(self, pairs):
        lexer.require(pairs, ("id",))
        ident = lexer.as_id(pairs, "id")
        if ident not in self.registry.exercises:
            raise lexer.CliError("NOT_FOUND")
        self.record("REMOVEEX")
        del self.registry.exercises[ident]
        return [f"OK REMOVEEX id={ident} count={self.registry.exercise_count()}"]

    def plan(self, pairs):
        lexer.require(pairs, ("id", "weeks", "days"))
        ident = lexer.as_id(pairs, "id")
        weeks = lexer.as_int(pairs, "weeks", 1, 4)
        days = lexer.as_int(pairs, "days", 1, 5)
        client = self.registry.clients.get(ident)
        if client is None:
            raise lexer.CliError("NOT_FOUND")
        pool = self.registry.usable(client)
        if not pool:
            raise lexer.CliError("NO_EXERCISES")
        focus_cycle = domain.FOCUS[client["goal"]]
        lines = [f"PLAN user={ident} weeks={weeks} days={days} pool={len(pool)}"]
        total = 0
        for index in range(weeks * days):
            week = index // days + 1
            day = index % days + 1
            focus = focus_cycle[index % len(focus_cycle)]
            ranked = sorted(pool, key=lambda ex: (ex["muscle"] != focus, -ex["dur"], ex["id"]))
            picked = ranked[:3]
            minutes = sum(ex["dur"] for ex in picked)
            total += minutes
            names = ",".join(ex["id"] for ex in picked)
            sets, reps = domain.PRESCRIBE[client["goal"]]
            lines.append(f"DAY w={week} d={day} focus={focus} ex={names} "
                         f"min={minutes} sets={sets} reps={reps}")
        lines.append(f"OK PLAN user={ident} days={weeks * days} total={total} pool={len(pool)}")
        self.record("PLAN")
        client["plan"] = (weeks, days, total)
        return lines

    def log(self, pairs):
        lexer.require(pairs, ("id", "ex", "reps", "load"))
        ident = lexer.as_id(pairs, "id")
        ex_id = lexer.as_id(pairs, "ex")
        reps = lexer.as_int(pairs, "reps", 1, 50)
        load = lexer.as_int(pairs, "load", 0, 500)
        client = self.registry.clients.get(ident)
        if client is None:
            raise lexer.CliError("NOT_FOUND")
        exercise = self.registry.exercises.get(ex_id)
        if exercise is None:
            raise lexer.CliError("NOT_FOUND")
        if not domain.compatible(client, exercise):
            raise lexer.CliError("NOT_ELIGIBLE")
        volume = reps * load
        self.record("LOG")
        client["sessions"].append(volume)
        if len(client["sessions"]) > domain.MAX_SESSIONS:
            del client["sessions"][0]
        client["count"] += 1
        client["total"] += volume
        client["best"] = max(client["best"], volume)
        client["muscles"][exercise["muscle"]] += volume
        return [f"OK LOG user={ident} ex={ex_id} volume={volume} "
                f"sessions={client['count']} total={client['total']}"]

    def rollback(self, _pairs=None):
        entry = self.journal.pop()
        if entry is None:
            raise lexer.CliError("NO_HISTORY")
        self.journal.restore(self.registry, entry["snapshot"])
        return [f"OK ROLLBACK step={entry['step']} depth={self.journal.depth()}"]
