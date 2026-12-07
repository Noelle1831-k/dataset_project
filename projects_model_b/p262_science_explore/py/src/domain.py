"""Domain entities, vocabularies and invariant checks for lab sessions."""

DOMAINS = ("physics", "chemistry", "biology")
INSTRUMENTS = ("microscope", "calorimeter", "telescope", "reactor", "sequencer")

INSTRUMENT_POLICY = {
    "physics": ("telescope", "calorimeter"),
    "chemistry": ("calorimeter", "reactor"),
    "biology": ("microscope", "sequencer"),
}

CALIBRATION_LOW = 0
CALIBRATION_HIGH = 10000
TRIAL_LOW = -1000
TRIAL_HIGH = 1000
MAX_TRIALS = 12
DENSITY_BONUS_TRIALS = 12
DENSITY_BONUS = 1600

CLASS_ELITE = "elite"
CLASS_NOMINAL = "nominal"
CLASS_SPARSE = "sparse"


class DomainError(Exception):
    """Raised when a decoded command violates a domain invariant."""

    def __init__(self, code, detail=""):
        super().__init__(code)
        self.code = code
        self.detail = detail


class Session:
    """A single instrument session holding its ordered trial measurements."""

    __slots__ = ("sid", "domain", "instrument", "calibration", "trials")

    def __init__(self, sid, domain, instrument, calibration):
        self.sid = sid
        self.domain = domain
        self.instrument = instrument
        self.calibration = calibration
        self.trials = []

    def clone(self):
        """Return a deep copy suitable for journal snapshots."""
        copy = Session(self.sid, self.domain, self.instrument, self.calibration)
        copy.trials = list(self.trials)
        return copy

    def sorted_trials(self):
        return sorted(self.trials)

    def median(self):
        """Lower median: index (n-1)//2 of the sorted trials, never divides."""
        if not self.trials:
            return 0
        ordered = self.sorted_trials()
        return ordered[(len(ordered) - 1) // 2]

    def spread(self):
        if len(self.trials) < 2:
            return 0
        ordered = self.sorted_trials()
        return ordered[-1] - ordered[0]

    def outliers(self):
        """Trials far outside the spread window around the median."""
        if not self.trials:
            return 0
        middle = self.median()
        window = self.spread()
        total = 0
        for value in self.trials:
            delta = value - middle
            if delta < 0:
                delta = -delta
            if delta * 2 > window and delta > 40:
                total += 1
        return total

    def density_class(self):
        if not self.trials:
            return CLASS_SPARSE
        if len(self.trials) >= DENSITY_BONUS_TRIALS:
            return CLASS_ELITE
        return CLASS_NOMINAL


def build_session(sid, domain, instrument, calibration):
    """Validate the instrument/domain pairing and construct a session."""
    if domain not in DOMAINS:
        raise DomainError("BAD_DOMAIN", domain)
    if instrument not in INSTRUMENTS:
        raise DomainError("BAD_INSTRUMENT", instrument)
    if instrument not in INSTRUMENT_POLICY[domain]:
        raise DomainError("POLICY_INSTRUMENT", domain + "/" + instrument)
    if calibration < CALIBRATION_LOW or calibration > CALIBRATION_HIGH:
        raise DomainError("RANGE", "calibration")
    return Session(sid, domain, instrument, calibration)


def check_trial(value, count):
    """Validate a measurement against the value window and session capacity."""
    if value < TRIAL_LOW or value > TRIAL_HIGH:
        raise DomainError("RANGE", "trial")
    if count >= MAX_TRIALS:
        raise DomainError("CAPACITY", "trials")
    return value


def density_bonus(trial_count):
    """Extra activity credit granted to a fully populated session."""
    if trial_count >= DENSITY_BONUS_TRIALS:
        return DENSITY_BONUS
    return 0
