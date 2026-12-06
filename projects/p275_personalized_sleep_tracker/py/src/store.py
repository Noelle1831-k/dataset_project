"""Entity containers, indexing and derived sleep duration helpers."""

MAX_LOGS = 256
MAX_HIST = 64
MIN_DURATION = 60
MAX_DURATION = 900
CHRONO_IDEAL = (1290, 1350, 1410)


def clamp(value, low, high):
    if value < low:
        return low
    if value > high:
        return high
    return value


def norm_duration(bed, wake):
    span = wake - bed
    if span < 0:
        span += 1440
    return span


def chrono_ideal(chrono):
    return CHRONO_IDEAL[chrono]


def copy_log(log):
    return Log(log.lid, log.date, log.bed, log.wake, log.quality,
                log.caffeine, log.exercise)


class Log:
    __slots__ = ("lid", "date", "bed", "wake", "quality", "caffeine", "exercise")

    def __init__(self, lid, date, bed, wake, quality, caffeine, exercise):
        self.lid = lid
        self.date = date
        self.bed = bed
        self.wake = wake
        self.quality = quality
        self.caffeine = caffeine
        self.exercise = exercise

    def duration(self):
        return norm_duration(self.bed, self.wake)


class Action:
    __slots__ = ("kind", "lid", "field", "snap")

    def __init__(self, kind, lid, field=0, snap=None):
        self.kind = kind
        self.lid = lid
        self.field = field
        self.snap = snap


class User:
    __slots__ = ("uid", "name", "target", "chrono", "logs", "hist")

    def __init__(self, uid, name, target, chrono):
        self.uid = uid
        self.name = name
        self.target = target
        self.chrono = chrono
        self.logs = []
        self.hist = []

    def index_of(self, lid):
        index = 0
        while index < len(self.logs):
            if self.logs[index].lid == lid:
                return index
            index += 1
        return -1

    def find_log(self, lid):
        index = self.index_of(lid)
        if index < 0:
            return None
        return self.logs[index]


class World:
    __slots__ = ("users",)

    def __init__(self):
        self.users = {}

    def find_user(self, uid):
        return self.users.get(uid)

    def register(self, uid, name, target, chrono):
        user = User(uid, name, target, chrono)
        self.users[uid] = user
        return user


def read_field(log, field):
    if field == 1:
        return log.bed
    if field == 2:
        return log.wake
    if field == 3:
        return log.quality
    if field == 4:
        return log.caffeine
    if field == 5:
        return log.exercise
    return -1


def write_field(log, field, value):
    if field == 1:
        log.bed = value
    elif field == 2:
        log.wake = value
    elif field == 3:
        log.quality = value
    elif field == 4:
        log.caffeine = value
    elif field == 5:
        log.exercise = value
    elif field == 6:
        log.date = value


def date_ordinal(date):
    year = int(date[0:4])
    month = int(date[5:7])
    day = int(date[8:10])
    if month <= 2:
        year -= 1
    era = year // 400
    yoe = year - era * 400
    shifted = month - 3 if month > 2 else month + 9
    doy = (153 * shifted + 2) // 5 + day - 1
    doe = yoe * 365 + yoe // 4 - yoe // 100 + doy
    return era * 146097 + doe - 719468


def max_streak(user):
    days = []
    for log in user.logs:
        if log.quality >= 60:
            days.append(date_ordinal(log.date))
    days.sort()
    best = 0
    run = 0
    prev = None
    for day in days:
        if prev is not None and day == prev:
            continue
        if prev is not None and day == prev + 1:
            run += 1
        else:
            run = 1
        prev = day
        if run > best:
            best = run
    return best
