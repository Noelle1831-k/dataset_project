"""Statistical rollups and fixed-format report rendering."""


def summarize(registry):
    """Compute integer-only task and habit aggregates."""
    tasks = list(registry.tasks.values())
    estimates = sum(t.estimate for t in tasks)
    completed = sum(min(t.done, t.estimate) for t in tasks)
    progress_bp = 0 if estimates == 0 else completed * 10000 // estimates
    priorities = sorted(t.priority for t in tasks)
    mean_x100 = 0 if not tasks else sum(priorities) * 100 // len(tasks)
    median = 0 if not priorities else priorities[(len(priorities) - 1) // 2]
    habits = list(registry.habits.values())
    return {
        "tasks": len(tasks),
        "open": sum(1 for t in tasks if t.status() == "OPEN"),
        "done": sum(1 for t in tasks if t.status() == "DONE"),
        "progress_bp": progress_bp,
        "priority_mean_x100": mean_x100,
        "priority_median": median,
        "habits": len(habits),
        "checks": sum(h.checks for h in habits),
        "best_streak": max([h.best for h in habits] or [0]),
        "slots": len(registry.slots),
        "slot_minutes": sum(s.minutes for s in registry.slots),
    }


def report(registry):
    """Render one canonical aggregate report line."""
    values = summarize(registry)
    order = ("tasks", "open", "done", "progress_bp", "priority_mean_x100",
             "priority_median", "habits", "checks", "best_streak", "slots",
             "slot_minutes")
    body = " ".join("%s=%d" % (key, values[key]) for key in order)
    return ["REPORT " + body]
