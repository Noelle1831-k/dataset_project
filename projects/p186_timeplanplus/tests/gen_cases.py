"""Deterministic generator for the TimePlanPlus semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, 'cases')
PLAN_FIELDS = ['prio', 'deadline', 'start', 'dur', 'done']
HABITS = ['run', 'read', 'code', 'stretch', 'water']

BUILT = []


def add(case_id, tag, description, lines, timeout_ms=2000):
    BUILT.append({
        'id': case_id,
        'tag': tag,
        'description': description,
        'lines': lines,
        'timeout_ms': timeout_ms,
    })


def add_block(case_id, tag, description, block, timeout_ms=2000):
    add(case_id, tag, description, block.strip('\n').split('\n'), timeout_ms)


add_block('01_smoke_basic', 'smoke', 'Two task adds, one log, ranking and stats.',
          """
ADD_TASK alpha 5 10 0 60
ADD_TASK beta 3 4 60 30
LOG alpha 25
TOP 2
STATS
""")

add_block('02_smoke_workflow', 'smoke', 'Add, log, plan, update, undo and redo round trip.',
          """
ADD_TASK write 4 2 0 90
ADD_TASK review 2 5 0 45
LOG write 45
PLAN 120
UPD_TASK review prio 5
TOP 3
UNDO
STATS
REDO
STATS
""")

add_block('03_func_crud_lifecycle', 'functional', 'Delete, re-add, log and delete again.',
          """
ADD_TASK t1 1 1 0 10
ADD_TASK t2 2 2 10 20
ADD_TASK t3 3 3 30 30
DEL_TASK t2
ADD_TASK t2 4 4 40 40
LOG t3 30
DEL_TASK t1
STATS
DEL_TASK t1
""")

add_block('04_func_update_fields', 'functional', 'Every update field plus duration/done constraints.',
          """
ADD_TASK job 4 8 0 100
UPD_TASK job prio 2
UPD_TASK job deadline 12
UPD_TASK job start 55
UPD_TASK job done 40
UPD_TASK job dur 40
UPD_TASK job done 41
UPD_TASK job dur 200
UPD_TASK job done 200
UPD_TASK job prio 0
UPD_TASK job bogus 5
TOP 1
STATS
""")

add_block('05_func_plan_packing', 'functional', 'Greedy padding across priority and deadline ordering.',
          """
ADD_TASK p1 5 3 0 40
ADD_TASK p2 4 1 40 30
ADD_TASK p3 4 2 70 20
ADD_TASK p4 2 1 90 50
ADD_TASK p5 5 3 0 25
LOG p1 40
PLAN 50
PLAN 100
PLAN 1
""")

add_block('06_func_ranking_ties', 'functional', 'Ratio ties resolved by cross-multiplication then id.',
          """
ADD_TASK a1 3 5 0 60
ADD_TASK a2 3 5 0 60
ADD_TASK a3 3 5 0 60
LOG a2 30
LOG a3 60
ADD_TASK r1 1 2 0 100
ADD_TASK r2 1 2 0 50
ADD_TASK q1 2 9 0 20
ADD_TASK q2 2 7 0 10
LOG q1 10
LOG q2 5
TOP 7
""")

add_block('07_func_undo_redo', 'functional', 'Undo drains the stack, redo replays snapshots.',
          """
ADD_TASK u1 5 1 0 30
ADD_TASK u2 4 2 0 40
LOG u1 10
HABIT walk 2
UNDO
UNDO
TOP 2
REDO
STATS
UNDO
UNDO
UNDO
UNDO
UNDO
REDO
REDO
""")

add_block('08_func_habit_streaks', 'functional', 'Streak growth, reset on negative deltas, floor at zero.',
          """
HABIT run 1
HABIT run 1
HABIT run -1
HABIT run 5
HABIT read 3
HABIT read -5
HABIT read -1
HABIT run 0
STATS
""")

add_block('09_func_stats_integer', 'functional', 'Integer mean, median and percent for odd counts.',
          """
ADD_TASK s1 3 1 0 10
ADD_TASK s2 3 2 0 20
ADD_TASK s3 3 3 0 35
LOG s1 5
LOG s2 20
STATS
""")

add_block('10_func_cross_state', 'functional', 'Undo restores state consumed by plan, top and stats.',
          """
ADD_TASK c1 2 1 0 10
ADD_TASK c2 2 2 0 20
LOG c1 10
UNDO
PLAN 30
DEL_TASK c2
UNDO
TOP 2
STATS
""")

add('11_edge_empty', 'boundary', 'Empty and whitespace-only stdin produce no output.',
    ['', '   ', '\t', '  \t  ', ''])

add_block('12_edge_thresholds', 'boundary', 'Exact boundary values for prio, deadline, dur and budget.',
          """
ADD_TASK lo 1 0 0 1
ADD_TASK hi 5 100000 100000 100000
LOG lo 1
LOG lo 1
LOG hi 100000
LOG hi 1
UPD_TASK hi deadline 100000
PLAN 1
PLAN 100000
TOP 1000
STATS
""")

add_block('13_edge_zero_neg_extremes', 'boundary', 'Zero and negative tokens across every command.',
          """
HABIT zero 0
HABIT neg -1000
ADD_TASK bad1 0 5 0 10
ADD_TASK bad2 5 -1 0 10
ADD_TASK bad3 5 5 -5 10
ADD_TASK bad4 5 5 0 0
ADD_TASK ok 5 0 0 10
LOG ok 0
LOG ok -3
UPD_TASK ok done -1
UPD_TASK ok prio 6
HABIT zero -1000
HABIT zero 1
STATS
""")

add_block('14_edge_single_and_ties', 'boundary', 'Single task history then three identical tied tasks.',
          """
ADD_TASK solo 5 3 0 7
TOP 1
LOG solo 7
TOP 1
PLAN 5
STATS
ADD_TASK z1 3 4 0 9
ADD_TASK z2 3 4 0 9
ADD_TASK z3 3 4 0 9
TOP 4
""")

add_block('15_cf_early_exits', 'control_flow', 'QUIT with arguments recovers; bare QUIT exits immediately.',
          """
ADD_TASK e1 5 1 0 10
LOG e1 10
QUIT extra
STATS
QUIT
STATS
BAD_CMD
""")

add_block('16_cf_loop_continue_break', 'control_flow', 'Blank and invalid lines never stop the command loop.',
          """
ADD_TASK l1 4 1 0 20

BAD_CMD x
LOG l1 5
HABIT run 2
   
PLAN 20
UPD_TASK l1 7
TOP 3
UNDO extra
DEL_TASK l1
ADD_TASK l1 2 9 0 15
STATS
""")

add_block('17_err_syntax_args', 'error_handling', 'Every arity, token and identifier error code.',
          """
ADD_TASK
ADD_TASK t1
ADD_TASK t1 5 5 0 10 extra
UPD_TASK t1
DEL_TASK
LOG t1
LOG t1 abc
HABIT
HABIT run 1x
PLAN
PLAN 0
TOP
TOP -5
STATS extra
UNDO extra
ADD_TASK bad_id! 1 1 0 10
ADD_TASK 12345678901234567 1 1 0 10
NOPE a b
""")

add_block('18_err_domain_recovery', 'error_handling', 'Domain errors followed by valid recovery commands.',
          """
ADD_TASK d1 3 5 0 20
ADD_TASK d1 3 5 0 20
LOG ghost 5
LOG d1 20
LOG d1 5
UPD_TASK d1 done 99
UNDO
UNDO
ADD_TASK d2 4 2 0 30
LOG d2 15
PLAN 40
STATS
""")

add_block('21_func_plan_mixed', 'functional', 'Plans with finished, tiny and over-budget candidates.',
          """
ADD_TASK m1 1 1 0 100
LOG m1 100
ADD_TASK m2 5 9 0 7
ADD_TASK m3 4 4 0 3
PLAN 10
PLAN 3
PLAN 2
TOP 3
STATS
""")

add_block('22_edge_habit_floor', 'boundary', 'Habit counts clamp at zero while best streak is retained.',
          """
HABIT cook 2
HABIT cook 3
HABIT cook -10
STATS
HABIT cook 1
HABIT cook -1
HABIT cook 4
STATS
""")


def make_stress_scale():
    rng = random.Random(2026)
    lines = []
    for step in range(720):
        roll = rng.random()
        task_id = 't%03d' % rng.randrange(80)
        if roll < 0.34:
            dur = rng.choice([5, 10, 15, 25, 30, 45, 60, 90, 120])
            lines.append('ADD_TASK %s %d %d %d %d' % (
                task_id, rng.randint(1, 5), rng.randint(0, 600),
                rng.randint(0, 240), dur))
        elif roll < 0.46:
            field = PLAN_FIELDS[rng.randrange(5)]
            if field == 'done':
                value = rng.randint(0, 120)
            elif field == 'prio':
                value = rng.randint(1, 5)
            elif field == 'dur':
                value = rng.choice([5, 10, 15, 25, 30, 45, 60, 90, 120])
            else:
                value = rng.randint(0, 600)
            lines.append('UPD_TASK %s %s %d' % (task_id, field, value))
        elif roll < 0.54:
            lines.append('DEL_TASK ' + task_id)
        elif roll < 0.70:
            lines.append('LOG %s %d' % (task_id, rng.randint(1, 40)))
        elif roll < 0.78:
            lines.append('HABIT %s %d' % (HABITS[rng.randrange(5)], rng.randint(-2, 3)))
        elif roll < 0.86:
            lines.append('PLAN %d' % rng.randint(1, 400))
        elif roll < 0.92:
            lines.append('TOP %d' % rng.randint(1, 15))
        elif roll < 0.97:
            lines.append('STATS')
        else:
            lines.append('UNDO')
    lines.append('STATS')
    lines.append('QUIT')
    return lines


def make_stress_churn():
    rng = random.Random(2027)
    lines = []
    for step in range(640):
        roll = rng.random()
        task_id = 'c%02d' % rng.randrange(40)
        if roll < 0.28:
            lines.append('ADD_TASK %s %d %d %d %d' % (
                task_id, rng.randint(1, 5), rng.randint(0, 120),
                rng.randint(0, 60), rng.choice([3, 6, 12, 24, 36, 48])))
        elif roll < 0.46:
            lines.append('DEL_TASK ' + task_id)
        elif roll < 0.60:
            lines.append('LOG %s %d' % (task_id, rng.randint(1, 30)))
        elif roll < 0.70:
            lines.append('UNDO')
        elif roll < 0.78:
            lines.append('REDO')
        elif roll < 0.88:
            field = PLAN_FIELDS[rng.randrange(5)]
            value = rng.randint(-1, 60)
            lines.append('UPD_TASK %s %s %d' % (task_id, field, value))
        elif roll < 0.92:
            lines.append('PLAN %d' % rng.randint(1, 150))
        elif roll < 0.96:
            lines.append('TOP %d' % rng.randint(1, 8))
        else:
            lines.append('STATS')
    lines.append('HABIT run 3')
    lines.append('STATS')
    lines.append('QUIT')
    return lines


add('19_stress_scale', 'stress', '720 deterministic mixed commands over an 80-id pool.',
    make_stress_scale(), 4000)
add('20_stress_adversarial_churn', 'stress', '640 interleaved add/del/log/undo/redo/query commands.',
    make_stress_churn(), 4000)


def emit():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest_cases = []
    for case in BUILT:
        in_name = case['id'] + '.in'
        in_rel = os.path.join('cases', in_name)
        body = '\n'.join(case['lines'])
        if body:
            body += '\n'
        with open(os.path.join(CASES_DIR, in_name), 'w', encoding='utf-8') as handle:
            handle.write(body)
        manifest_cases.append({
            'id': case['id'],
            'tag': case['tag'],
            'in_file': in_rel,
            'out_file': os.path.join('cases', case['id'] + '.out'),
            'expected_exit_code': 0,
            'timeout_ms': case['timeout_ms'],
            'description': case['description'],
        })
    manifest = {
        'schema_version': '2.0',
        'task_id': 'p186_timeplanplus',
        'default_timeout_ms': 2000,
        'float_tol': None,
        'cases': manifest_cases,
    }
    with open(os.path.join(HERE, 'manifest.json'), 'w', encoding='utf-8') as handle:
        json.dump(manifest, handle, indent=2, ensure_ascii=False)
        handle.write('\n')
    print('cases=%d tags=%s' % (
        len(manifest_cases),
        sorted(set(case['tag'] for case in manifest_cases))))


if __name__ == '__main__':
    emit()
