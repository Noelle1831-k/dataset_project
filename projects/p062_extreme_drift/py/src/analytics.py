import query


def stats_line(session):
    run_count = len(session["runs"])
    total = 0
    for run in session["runs"]:
        total += run["score"]
    average = 0
    if run_count > 0:
        average = total // run_count
    leader, best = query.leader(session)
    if leader is None:
        leader = "-"
    return (
        "STATS cars="
        + str(len(session["cars"]))
        + " runs="
        + str(run_count)
        + " total="
        + str(total)
        + " avg="
        + str(average)
        + " best="
        + str(best)
        + " leader="
        + leader
    )
