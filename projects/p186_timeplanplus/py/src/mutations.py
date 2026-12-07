"""Task create/update/delete, work logging and habit transitions."""

from parser import parse_bounded, parse_id
from store import ADD_FIELDS, FIELD_LIMITS, find_task, habit_entry, make_task


def err(code):
    return 'ERR ' + code


def do_add(state, args):
    if len(args) != 5:
        return err('BAD_ARGS')
    task_id, code = parse_id(args[0])
    if code is not None:
        return err(code)
    values = []
    for index in range(1, 5):
        field = ADD_FIELDS[index - 1]
        value, code = parse_bounded(args[index], FIELD_LIMITS[field][0], FIELD_LIMITS[field][1])
        if code is not None:
            return err(code)
        values.append(value)
    if find_task(state, task_id) is not None:
        return err('DUP_ID')
    state['tasks'][task_id] = make_task(values[0], values[1], values[2], values[3])
    return 'OK ADD %s %d %d %d %d' % (task_id, values[0], values[1], values[2], values[3])


def do_upd(state, args):
    if len(args) != 3:
        return err('BAD_ARGS')
    task_id, code = parse_id(args[0])
    if code is not None:
        return err(code)
    task = find_task(state, task_id)
    if task is None:
        return err('NO_ID')
    field = args[1]
    if field not in FIELD_LIMITS:
        return err('BAD_FIELD')
    low, high = FIELD_LIMITS[field]
    if field == 'done':
        high = task['dur']
    value, code = parse_bounded(args[2], low, high)
    if code is not None:
        return err(code)
    if field == 'dur' and value < task['done']:
        return err('BAD_RANGE')
    task[field] = value
    return 'OK UPD %s %s %d' % (task_id, field, value)


def do_del(state, args):
    if len(args) != 1:
        return err('BAD_ARGS')
    task_id, code = parse_id(args[0])
    if code is not None:
        return err(code)
    if find_task(state, task_id) is None:
        return err('NO_ID')
    del state['tasks'][task_id]
    return 'OK DEL ' + task_id


def do_log(state, args):
    if len(args) != 2:
        return err('BAD_ARGS')
    task_id, code = parse_id(args[0])
    if code is not None:
        return err(code)
    minutes, code = parse_bounded(args[1], 1, 100000)
    if code is not None:
        return err(code)
    task = find_task(state, task_id)
    if task is None:
        return err('NO_ID')
    if task['done'] >= task['dur']:
        return err('ALREADY_DONE')
    task['done'] += minutes
    if task['done'] > task['dur']:
        task['done'] = task['dur']
    status = 'DONE' if task['done'] >= task['dur'] else 'OPEN'
    return 'OK LOG %s %d %d %s' % (task_id, task['done'], task['dur'], status)


def do_habit(state, args):
    if len(args) != 2:
        return err('BAD_ARGS')
    name, code = parse_id(args[0])
    if code is not None:
        return err(code)
    delta, code = parse_bounded(args[1], -1000, 1000)
    if code is not None:
        return err(code)
    if delta == 0:
        return err('BAD_RANGE')
    entry = habit_entry(state, name)
    entry['count'] += delta
    if entry['count'] < 0:
        entry['count'] = 0
    if delta > 0:
        entry['streak'] += 1
        if entry['streak'] > entry['best']:
            entry['best'] = entry['streak']
    else:
        entry['streak'] = 0
    return 'OK HABIT %s %d %d %d' % (name, entry['count'], entry['streak'], entry['best'])
