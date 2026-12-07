"""Aggregate statistics over live records: totals, means, medians, grades."""

import ranking


def floor_mean(total, count):
    if count <= 0:
        return 0
    return total // count


def lower_median(values):
    """Lower median of an already sorted list; 0 for an empty list."""
    if not values:
        return 0
    index = (len(values) - 1) // 2
    return values[index]


def cmd_stats(table, args):
    if len(args) != 0:
        print("ERR SYNTAX")
        return
    count = table.count()
    if count == 0:
        print("STATS count=0 ops_total=0 ops_mean=0 ops_median=0 space_total=0 "
              "score_mean=0 score_median=0 score_min=0 score_max=0 "
              "grade_a=0 grade_b=0 grade_c=0 grade_d=0 grade_e=0")
        return
    ops_total = 0
    space_total = 0
    score_total = 0
    score_min = 10000
    score_max = 0
    grade_counts = [0, 0, 0, 0, 0]
    ops_values = []
    score_values = []
    for record in table.items:
        score = ranking.score_of(record)
        ops_total += record.ops
        space_total += record.space
        score_total += score
        score_values.append(score)
        ops_values.append(record.ops)
        if score < score_min:
            score_min = score
        if score > score_max:
            score_max = score
        grade = ranking.grade_of(record)
        slot = ord(grade) - ord("A")
        grade_counts[slot] += 1
    ops_values.sort()
    score_values.sort()
    print("STATS count=%d ops_total=%d ops_mean=%d ops_median=%d space_total=%d "
          "score_mean=%d score_median=%d score_min=%d score_max=%d "
          "grade_a=%d grade_b=%d grade_c=%d grade_d=%d grade_e=%d" % (
              count,
              ops_total,
              floor_mean(ops_total, count),
              lower_median(ops_values),
              space_total,
              floor_mean(score_total, count),
              lower_median(score_values),
              score_min,
              score_max,
              grade_counts[0],
              grade_counts[1],
              grade_counts[2],
              grade_counts[3],
              grade_counts[4],
          ))
