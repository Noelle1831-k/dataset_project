from ranking import efficiency
from store import active_tasks, total_wage


def median_value(values):
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def analyze(state):
    count = len(state["employees"])
    skill_sum = 0
    perf_sum = 0
    completed_sum = 0
    training_sum = 0
    best = 0
    skills = []
    for emp in state["employees"]:
        skill_sum += emp.skill
        perf_sum += emp.perf
        completed_sum += emp.completed
        training_sum += emp.trainings
        skills.append(emp.skill)
        score = efficiency(emp)
        if score > best:
            best = score
    if count > 0:
        avg_skill = skill_sum // count
        avg_perf = perf_sum // count
    else:
        avg_skill = 0
        avg_perf = 0
    return {
        "count": count,
        "budget": state["budget"],
        "capacity": state["capacity"],
        "step": state["step"],
        "avg_skill": avg_skill,
        "avg_perf": avg_perf,
        "median_skill": median_value(skills),
        "wage": total_wage(state),
        "active": active_tasks(state),
        "completed": completed_sum,
        "trainings": training_sum,
        "best": best,
    }


def stats_line(state):
    data = analyze(state)
    return (
        f"OK STATS {data['count']} {data['budget']} {data['capacity']} "
        f"{data['step']} {data['avg_skill']} {data['avg_perf']} "
        f"{data['median_skill']} {data['wage']} {data['active']} "
        f"{data['completed']} {data['trainings']} {data['best']}"
    )
