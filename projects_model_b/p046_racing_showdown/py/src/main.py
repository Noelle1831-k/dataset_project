"""Command router and stdin-to-stdout loop for Racing Showdown."""
import sys

import domain
import journal
import lexer
import metrics
import ops
import registry
import search


class RacingApp:
    """Owns one race timeline and its bounded rollback journal."""

    def __init__(self):
        self.state = domain.RaceState()
        self.journal = journal.Journal()
        self.registry = registry.Registry(self.state)
        self.stop = False

    def emit(self, text):
        print(text)

    def fail(self, code):
        self.emit("ERR %s" % code)

    def bind_state(self, state):
        self.state = state
        self.registry = registry.Registry(state)

    def execute(self, raw):
        line, error = lexer.parse_line(raw)
        if error is not None:
            self.fail(error)
            return
        command = line.command
        if command in ("EXIT", "QUIT"):
            if line.pairs:
                self.fail("SYNTAX")
            else:
                self.stop = True
            return
        if command == "INIT":
            self.cmd_init(line)
        elif command == "REGISTER":
            self.cmd_register(line)
        elif command == "STRATEGY":
            self.cmd_strategy(line)
        elif command == "STEP":
            self.cmd_step(line)
        elif command == "STANDINGS":
            self.cmd_standings(line)
        elif command == "INSPECT":
            self.cmd_inspect(line)
        elif command == "UNDO":
            self.cmd_undo(line)
        else:
            self.fail("UNKNOWN")

    def cmd_init(self, line):
        if lexer.check_keys(line, ("track", "laps", "grip")):
            return self.fail("SYNTAX")
        track, code = lexer.get_int(line, "track", 1000, 5000)
        if code:
            return self.fail(code)
        laps, code = lexer.get_int(line, "laps", 1, 20)
        if code:
            return self.fail(code)
        grip, code = lexer.get_int(line, "grip", 20, 100)
        if code:
            return self.fail(code)
        self.bind_state(domain.RaceState(domain.RaceConfig(track, laps, grip)))
        self.journal.clear()
        self.emit("OK INIT track=%d laps=%d grip=%d tick=0 cars=0" % (track, laps, grip))

    def cmd_register(self, line):
        allowed = ("id", "team", "speed", "grip", "boost", "mode", "aggression")
        if lexer.check_keys(line, allowed):
            return self.fail("SYNTAX")
        cid, code = lexer.get_name(line, "id")
        if code:
            return self.fail(code)
        team, code = lexer.get_name(line, "team")
        if code:
            return self.fail(code)
        values = {}
        for key, low, high, required in (
            ("speed", 1, 100, True), ("grip", 1, 100, True),
            ("boost", 1, 100, True), ("aggression", 0, 100, False),
        ):
            values[key], code = lexer.get_int(line, key, low, high, required)
            if code:
                return self.fail(code)
        mode, code = lexer.get_choice(line, "mode", domain.MODES, False)
        if code:
            return self.fail(code)
        mode = mode or "PACE"
        car = domain.make_car(cid, team, values["speed"], values["grip"], values["boost"], mode, values["aggression"])
        if car is None:
            return self.fail("RANGE")
        if self.registry.has(cid):
            return self.fail("DUPLICATE")
        if self.registry.count() >= domain.MAX_CARS:
            return self.fail("RANGE")
        self.journal.push(self.state)
        self.registry.add(car)
        self.emit(
            "OK REGISTER id=%s team=%s speed=%d grip=%d boost=%d mode=%s aggression=%d"
            % (cid, team, car.speed, car.grip, car.boost, car.mode, car.aggression)
        )

    def cmd_strategy(self, line):
        if lexer.check_keys(line, ("id", "mode", "aggression")):
            return self.fail("SYNTAX")
        cid, code = lexer.get_name(line, "id")
        if code:
            return self.fail(code)
        mode, code = lexer.get_choice(line, "mode", domain.MODES)
        if code:
            return self.fail(code)
        aggression, code = lexer.get_int(line, "aggression", 0, 100, False)
        if code:
            return self.fail(code)
        car = self.registry.find(cid)
        if car is None:
            return self.fail("NOT_FOUND")
        self.journal.push(self.state)
        code = ops.apply_strategy(car, mode, aggression)
        if code:
            self.journal.snapshots.pop()
            return self.fail(code)
        self.emit("OK STRATEGY id=%s mode=%s aggression=%d" % (cid, mode, aggression))

    def cmd_step(self, line):
        if lexer.check_keys(line, ("n",)):
            return self.fail("SYNTAX")
        count, code = lexer.get_int(line, "n", 1, 20)
        if code:
            return self.fail(code)
        if self.registry.count() == 0:
            return self.fail("EMPTY")
        if self.registry.active_count() == 0:
            return self.fail("COMPLETE")
        self.journal.push(self.state)
        ops.run_steps(self.state, count, self.emit)

    def cmd_standings(self, line):
        if lexer.check_keys(line, ("team", "min_score", "sort", "top")):
            return self.fail("SYNTAX")
        team, code = lexer.get_name(line, "team", False)
        if code:
            return self.fail(code)
        min_score, code = lexer.get_int(line, "min_score", 0, 1000000, False)
        if code:
            return self.fail(code)
        sort_mode, code = lexer.get_choice(line, "sort", search.SORTS, False)
        if code:
            return self.fail(code)
        sort_mode = sort_mode or "score"
        top, code = lexer.get_int(line, "top", 1, domain.MAX_CARS, False)
        if code:
            return self.fail(code)
        top = top or domain.MAX_CARS
        cohort = search.select_cars(self.state, team or None, min_score)
        if not cohort:
            return self.fail("EMPTY")
        ranked = search.rank_cars(self.state, team or None, min_score, sort_mode, top)
        self.emit("LEADERBOARD count=%d shown=%d sort=%s" % (len(cohort), len(ranked), sort_mode))
        for pos, car in enumerate(ranked, 1):
            self.emit(metrics.rank_line(pos, car))
        self.emit(metrics.metric_line(metrics.aggregate(cohort)))

    def cmd_inspect(self, line):
        if lexer.check_keys(line, ("id",)):
            return self.fail("SYNTAX")
        cid, code = lexer.get_name(line, "id")
        if code:
            return self.fail(code)
        car = self.registry.find(cid)
        if car is None:
            return self.fail("NOT_FOUND")
        self.emit(metrics.car_line(car))

    def cmd_undo(self, line):
        if lexer.check_keys(line, ("steps",)):
            return self.fail("SYNTAX")
        steps, code = lexer.get_int(line, "steps", 1, 50, False)
        if code:
            return self.fail(code)
        steps = steps or 1
        restored, code = self.journal.undo(self.state, steps)
        if code:
            return self.fail(code)
        self.bind_state(restored)
        self.emit(
            "OK UNDO steps=%d tick=%d cars=%d"
            % (steps, self.state.tick, len(self.state.cars))
        )

    def run(self):
        for raw in sys.stdin:
            if not raw.strip():
                continue
            try:
                self.execute(raw)
            except (ValueError, OverflowError):
                self.fail("SYNTAX")
            if self.stop:
                break
        return 0


def main():
    """Create the application and run until EOF or an explicit exit token."""
    app = RacingApp()
    return app.run()


if __name__ == "__main__":
    sys.exit(main())
