"""Drift-domain entities, track profiles and the integer scoring kernel."""

from dataclasses import dataclass

from lexer import LexError

TRACKS = {
    "COAST": (150, 240, 30, 60, 100),
    "CANYON": (170, 280, 35, 65, 112),
    "HARBOR": (120, 200, 25, 50, 95),
    "ALPINE": (140, 230, 40, 70, 108),
    "NEON": (200, 320, 30, 55, 120),
}
CAR_BPS = {"RWD": 125, "AWD": 110, "FWD": 100}
CLASSES = ("RWD", "AWD", "FWD")
TIER_ELITE = 10000000
TIER_PRO = 1000000
MAX_DRIVERS = 64
MAX_HISTORY = 256


@dataclass
class DriftDriver:
    """One registered drifter with tune state and cumulative run totals."""

    driver_id: str
    car_class: str
    grip: int
    power: int
    runs: int = 0
    total: int = 0
    best: int = 0
    spins: int = 0
    grade: str = "NONE"


@dataclass
class Session:
    """Current track plus the measured surface grip."""

    track: str
    surface_grip: int


def clamp(value, lo, hi):
    """Clamp an integer into the closed interval."""
    if value < lo:
        return lo
    if value > hi:
        return hi
    return value


def track_profile(code):
    """Resolve a track code to its five tuning constants."""
    if code not in TRACKS:
        raise LexError("ARG")
    return TRACKS[code]


def new_driver(driver_id, car_class, grip, power):
    """Build a validated driver or raise the matching error code."""
    if car_class not in CAR_BPS:
        raise LexError("ARG")
    if grip < 0 or grip > 1000 or power < 0 or power > 1000:
        raise LexError("RANGE")
    return DriftDriver(driver_id, car_class, grip, power)


def tier_for(total):
    """Map a cumulative score onto the public tier ladder."""
    if total >= TIER_ELITE:
        return "ELITE"
    if total >= TIER_PRO:
        return "PRO"
    return "ROOKIE"


def control_value(driver, profile, angle, taps):
    """Integer control budget 0..1000 from angle, taps and car tune."""
    lo_speed, hi_speed, lo_angle, hi_angle, _mult = profile
    del lo_speed, hi_speed
    control = 1000
    if angle < lo_angle:
        control -= (lo_angle - angle) * 25
    elif angle > hi_angle:
        control -= (angle - hi_angle) * 25
    control -= abs(taps - 3) * 60
    control -= max(0, 400 - driver.grip) * 2
    control -= max(0, 350 - driver.power) * 2
    return clamp(control, 0, 1000)


def score_run(driver, session, sector, speed, angle, taps):
    """Apply the exact ordered integer score formula; return (score, grade, spin)."""
    lo_speed, hi_speed, lo_angle, hi_angle, track_mult = track_profile(session.track)
    control = control_value(driver, (lo_speed, hi_speed, lo_angle, hi_angle, track_mult), angle, taps)
    in_band = lo_speed <= speed <= hi_speed
    if in_band:
        bonus = 30
    else:
        dist = (lo_speed - speed) if speed < lo_speed else (speed - hi_speed)
        bonus = max(-80, -(dist * 3 // 2))
    smult = 100 + bonus
    raw = speed * (200 + control)
    score = raw * smult // 100
    score = score * track_mult // 100
    score = score * (100 + (sector - 1) * 15) // 100
    score = score * CAR_BPS[driver.car_class] // 100
    score = score * (600 + driver.grip) // 1000
    score = score * (600 + driver.power) // 1000
    score = score * (800 + session.surface_grip) // 1000
    spin = (driver.grip < 250 and speed > 200) or taps > 7 or angle > 80 or angle < 10
    if spin:
        return score // 2, "SPIN", True
    if control >= 900 and in_band and taps == 3:
        return score * 125 // 100, "PERFECT", False
    if control >= 700:
        return score * 110 // 100, "CLEAN", False
    return score, "MESSY", False
