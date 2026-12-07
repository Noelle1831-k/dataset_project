"""Core task and habit containers plus snapshot cloning."""

UNDO_LIMIT = 64
TASK_FIELDS = ('prio', 'deadline', 'start', 'dur', 'done')
ADD_FIELDS = ('prio', 'deadline', 'start', 'dur')
FIELD_LIMITS = {
    'prio': (1, 5),
    'deadline': (0, 100000),
    'start': (0, 100000),
    'dur': (1, 100000),
    'done': (0, 100000),
}


def new_state():
    return {'tasks': {}, 'habits': {}, 'undo': [], 'redo': []}


def task_status(task):
    if task['done'] >= task['dur']:
        return 'DONE'
    return 'OPEN'


def remaining(task):
    left = task['dur'] - task['done']
    if left < 0:
        return 0
    return left


def make_task(prio, deadline, start, dur):
    return {'prio': prio, 'deadline': deadline, 'start': start, 'dur': dur, 'done': 0}


def find_task(state, task_id):
    return state['tasks'].get(task_id)


def habit_entry(state, name):
    habits = state['habits']
    if name not in habits:
        habits[name] = {'count': 0, 'streak': 0, 'best': 0}
    return habits[name]


def clone_state(state):
    tasks = {}
    for task_id in state['tasks']:
        tasks[task_id] = dict(state['tasks'][task_id])
    habits = {}
    for name in state['habits']:
        habits[name] = dict(state['habits'][name])
    return {'tasks': tasks, 'habits': habits}


def restore_state(state, snapshot):
    state['tasks'] = snapshot['tasks']
    state['habits'] = snapshot['habits']
