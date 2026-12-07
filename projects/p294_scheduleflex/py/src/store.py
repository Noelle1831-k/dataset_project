"""Entity containers, indexing and slot occupancy primitives."""


class Task:
    __slots__ = ("tid", "title", "priority", "duration", "deadline", "start")

    def __init__(self, tid, title, priority, duration, deadline, start=-1):
        self.tid = tid
        self.title = title
        self.priority = priority
        self.duration = duration
        self.deadline = deadline
        self.start = start


class Store:
    def __init__(self):
        self.tasks = {}
        self.breaks = []
        self.open_min = 540
        self.close_min = 1020
        self.reverse_cmds = []


def new_store():
    return Store()


def find_task(st, tid):
    return st.tasks.get(tid)


def all_tasks(st):
    return list(st.tasks.values())


def unscheduled_tasks(st):
    out = []
    for task in st.tasks.values():
        if task.start < 0:
            out.append(task)
    return out


def usable_capacity(st):
    span = st.close_min - st.open_min
    consumed = 0
    for pair in st.breaks:
        consumed += pair[1] - pair[0]
    return span - consumed


def break_overlap(st, start, end):
    for pair in st.breaks:
        if start < pair[1] and pair[0] < end:
            return True
    return False


def slot_free(st, start, end, ignore_id):
    if break_overlap(st, start, end):
        return False
    for task in st.tasks.values():
        if task.start < 0 or task.tid == ignore_id:
            continue
        if start < task.start + task.duration and task.start < end:
            return False
    return True


def blocked_end(st, start, end, ignore_id):
    jump = -1
    for pair in st.breaks:
        if start < pair[1] and pair[0] < end:
            if pair[1] > jump:
                jump = pair[1]
    for task in st.tasks.values():
        if task.start < 0 or task.tid == ignore_id:
            continue
        if start < task.start + task.duration and task.start < end:
            if task.start + task.duration > jump:
                jump = task.start + task.duration
    return jump


def breaks_outside(st, open_min, close_min):
    for pair in st.breaks:
        if pair[0] < open_min or pair[1] > close_min:
            return True
    return False


def placements_outside(st, open_min, close_min):
    for task in st.tasks.values():
        if task.start < 0:
            continue
        if task.start < open_min or task.start + task.duration > close_min:
            return True
    return False
