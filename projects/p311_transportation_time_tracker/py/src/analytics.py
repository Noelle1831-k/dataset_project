SPEED = {"walk": 80, "bike": 250, "drive": 600, "transit": 400}
DELAY_BP = {"walk": 0, "bike": 25, "drive": 60, "transit": 45}
WAIT_BASE = {"walk": 0, "bike": 0, "drive": 1, "transit": 5}


def estimate(mode, dist, start, traffic):
    speed = SPEED[mode]
    base = (dist + speed - 1) // speed
    delaybp = traffic * DELAY_BP[mode]
    travel = (base * (10000 + delaybp) + 9999) // 10000
    wait = WAIT_BASE[mode]
    if mode == "transit":
        wait = 5 + start % 6
    return travel + wait


def delay_of(rec):
    if rec["actual"] is None:
        return None
    return rec["actual"] - rec["dur"]


def collect_stats(records):
    n = len(records)
    total = 0
    on_time = 0
    delayed = 0
    for rec in records:
        total += rec["dur"]
        d = delay_of(rec)
        if d is None:
            continue
        if d <= 5:
            on_time += 1
        else:
            delayed += 1
    if n == 0:
        return (0, 0, 0, 0, 0, 0, 0)
    durs = []
    for rec in records:
        durs.append(rec["dur"])
    durs.sort()
    mean = total // n
    median = durs[(n - 1) // 2]
    return (n, total, mean, median, durs[n - 1], on_time, delayed)


def format_stats(records):
    n, total, mean, median, mx, on_time, delayed = collect_stats(records)
    return "STATS %d %d %d %d %d %d %d" % (n, total, mean, median, mx, on_time, delayed)
