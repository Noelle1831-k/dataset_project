"""Stateful garage operations, range policy and personal-best triggers."""
import metrics
from domain import (
    BOOST_RANGE,
    CORNERS_RANGE,
    GRIP_RANGE,
    LENGTH_RANGE,
    PAR_RANGE,
    POWER_RANGE,
    TIME_RANGE,
    build_car,
    build_lap,
    build_track,
    classify,
    form_score,
    tier_for,
)
from lexer import bounded, parse_id, parse_int, require, TokenError


class OperationEngine:
    """Applies validated mutations to the registry and journal."""

    def __init__(self, registry, journal):
        self.reg = registry
        self.journal = journal

    def register(self, pairs):
        """Create a vehicle, rejecting duplicate identifiers."""
        car_raw, class_raw, power_raw, grip_raw = require(
            pairs, ("car", "class", "power", "grip")
        )
        ident = parse_id(car_raw)
        klass = classify_guarded(class_raw)
        power = bounded(parse_int(power_raw), *POWER_RANGE)
        grip = bounded(parse_int(grip_raw), *GRIP_RANGE)
        if self.reg.has_car(ident):
            raise TokenError("DUPLICATE")
        self.journal.capture(self.reg.state())
        self.reg.add_car(build_car(ident, klass, power, grip))
        return ["OK REGISTER car=%s class=%s" % (ident, klass)]

    def track(self, pairs):
        """Create a circuit, rejecting duplicate identifiers."""
        track_raw, length_raw, corners_raw, par_raw = require(
            pairs, ("track", "length", "corners", "par")
        )
        ident = parse_id(track_raw)
        length = bounded(parse_int(length_raw), *LENGTH_RANGE)
        corners = bounded(parse_int(corners_raw), *CORNERS_RANGE)
        par = bounded(parse_int(par_raw), *PAR_RANGE)
        if self.reg.has_track(ident):
            raise TokenError("DUPLICATE")
        self.journal.capture(self.reg.state())
        self.reg.add_track(build_track(ident, length, corners, par))
        return ["OK TRACK track=%s par=%d" % (ident, par)]

    def lap(self, pairs):
        """Record a lap and emit a PB line when the car improves."""
        car_raw, track_raw, time_raw, boost_raw, clean_raw = require(
            pairs, ("car", "track", "time", "boost", "clean")
        )
        car_id = parse_id(car_raw)
        track_id = parse_id(track_raw)
        if not self.reg.has_car(car_id):
            raise TokenError("NOT_FOUND")
        if not self.reg.has_track(track_id):
            raise TokenError("NOT_FOUND")
        time = bounded(parse_int(time_raw), *TIME_RANGE)
        boost = bounded(parse_int(boost_raw), *BOOST_RANGE)
        clean = bounded(parse_int(clean_raw), 0, 1)
        previous = [
            lap.time for lap in self.reg.laps_of_car(car_id) if lap.track == track_id
        ]
        self.journal.capture(self.reg.state())
        self.reg.add_lap(build_lap(car_id, track_id, time, boost, clean))
        lines = ["OK LAP car=%s track=%s time=%d" % (car_id, track_id, time)]
        if previous and time < min(previous):
            lines.append("PB car=%s track=%s best=%d" % (car_id, track_id, time))
        return lines

    def form(self, pairs):
        """Score a vehicle from its hardware and recorded attempts."""
        (car_raw,) = require(pairs, ("car",))
        car_id = parse_id(car_raw)
        car = self.reg.get_car(car_id)
        if car is None:
            raise TokenError("NOT_FOUND")
        laps = self.reg.laps_of_car(car_id)
        clean_laps = sum(1 for lap in laps if lap.clean == 1)
        boost_total = sum(lap.boost for lap in laps)
        score = form_score(car, clean_laps, boost_total)
        return [metrics.format_form(car_id, score, tier_for(score), len(laps))]


def classify_guarded(raw):
    """Translate the domain ValueError into a protocol-level failure."""
    try:
        return classify(raw)
    except ValueError as exc:
        raise TokenError("BAD_ARG") from exc
