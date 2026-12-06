def exercise_lines(state, category=None):
    chosen = []
    for eid in sorted(state["exercises"]):
        item = state["exercises"][eid]
        if category is not None and item["category"] != category:
            continue
        chosen.append(item)
    lines = ["EXLIST %d" % len(chosen)]
    for item in chosen:
        lines.append("EX %s %s %s %d %d %s %d %d" % (
            item["id"], item["name"], item["category"], item["minutes"],
            item["intensity"], item["equipment"], item["calories"], item["popularity"]))
    return lines


def profile_line(user):
    return "USER %s %d %s %d %s %d %d %d" % (
        user["id"], user["level"], user["goal"], user["max_minutes"],
        user["equipment"], user["sessions"], user["total_minutes"], user["total_calories"])


def plan_lines(plan):
    lines = ["PLAN %s %s %d %d %d" % (
        plan["id"], plan["user_id"], len(plan["items"]), plan["minutes"], plan["calories"])]
    for item in plan["items"]:
        lines.append("ITEM %s %d %d" % (item["id"], item["minutes"], item["intensity"]))
    return lines
