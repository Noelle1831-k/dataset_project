"""Filtering, candidate selection and raw aggregation over state."""

from store import remaining, task_status


def collect_tasks(state, status):
    rows = []
    for task_id in state['tasks']:
        task = state['tasks'][task_id]
        if status is None or task_status(task) == status:
            rows.append((task_id, task))
    return rows


def open_candidates(state):
    rows = []
    for task_id, task in collect_tasks(state, 'OPEN'):
        left = remaining(task)
        if left > 0:
            rows.append((task_id, task, left))
    return rows


def totals(state):
    total_dur = 0
    total_done = 0
    done_count = 0
    durations = []
    for task_id in state['tasks']:
        task = state['tasks'][task_id]
        total_dur += task['dur']
        total_done += task['done']
        durations.append(task['dur'])
        if task_status(task) == 'DONE':
            done_count += 1
    habit_sum = 0
    best_streak = 0
    for name in state['habits']:
        habit = state['habits'][name]
        habit_sum += habit['count']
        if habit['best'] > best_streak:
            best_streak = habit['best']
    return {
        'count': len(state['tasks']),
        'done': done_count,
        'open': len(state['tasks']) - done_count,
        'total_dur': total_dur,
        'total_done': total_done,
        'durations': durations,
        'habits': len(state['habits']),
        'habit_sum': habit_sum,
        'best_streak': best_streak,
    }
