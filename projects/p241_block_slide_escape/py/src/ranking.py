"""Completed-run records and deterministic multi-key ranking."""


def record_escape(state):
    run_id = state["run_id"]
    for record in state["records"]:
        if record["run"] == run_id:
            return False
    record = {
        "run": run_id,
        "level": state["level"],
        "moves": state["moves"],
        "slides": state["slides"],
        "actions": state["moves"] + state["slides"],
    }
    state["records"].append(record)
    return True


def rank_key(record):
    return (record["actions"], record["level"], record["run"])


def rank_records(state, top):
    ordered = sorted(state["records"], key=rank_key)
    shown = ordered[:top]
    lines = ["RANK total=%d shown=%d" % (len(ordered), len(shown))]
    index = 1
    for record in shown:
        lines.append("%d run=%d level=%d actions=%d moves=%d slides=%d" % (
            index, record["run"], record["level"], record["actions"],
            record["moves"], record["slides"]))
        index += 1
    return lines
