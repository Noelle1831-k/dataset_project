def max3(a, b, c):
    best = a
    if b > best:
        best = b
    if c > best:
        best = c
    return best


def form_points(store, tid):
    played = []
    for fid in store.fixture_ids_sorted():
        fixture = store.fixtures[fid]
        if not fixture["evaluated"]:
            continue
        if fixture["home"] != tid and fixture["away"] != tid:
            continue
        played.append(fixture)
    total = 0
    start = len(played) - 5
    if start < 0:
        start = 0
    idx = start
    while idx < len(played):
        fixture = played[idx]
        if fixture["actual"] == "DRAW":
            total += 1
        elif fixture["actual"] == "HOME" and fixture["home"] == tid:
            total += 3
        elif fixture["actual"] == "AWAY" and fixture["away"] == tid:
            total += 3
        idx += 1
    return total


def team_power(store, tid, at_home):
    team = store.teams[tid]
    games = team["w"] + team["d"] + team["l"]
    den = games if games > 0 else 1
    attack = (team["gf"] * 100) // den
    defence = (team["ga"] * 100) // den
    form = form_points(store, tid)
    power = 30 * team["w"] + 10 * team["d"] - 15 * team["l"]
    power = power + form * 25 + attack - defence
    if at_home:
        power = power + 200
    return power


def distribution(store, fid):
    fixture = store.fixtures[fid]
    home_strength = team_power(store, fixture["home"], True) + 1200
    away_strength = team_power(store, fixture["away"], False) + 1200
    if home_strength < 1:
        home_strength = 1
    if away_strength < 1:
        away_strength = 1
    draw_weight = (home_strength + away_strength) // 3 + 300
    total = home_strength + away_strength + draw_weight
    p_home = home_strength * 10000 // total
    p_away = away_strength * 10000 // total
    p_draw = 10000 - p_home - p_away
    return p_home, p_draw, p_away


def pick_outcome(p_home, p_draw, p_away):
    if p_home >= p_draw and p_home >= p_away:
        return "HOME"
    if p_draw >= p_away:
        return "DRAW"
    return "AWAY"


def skill_score(p_home, p_draw, p_away, actual):
    flag_home = 1 if actual == "HOME" else 0
    flag_draw = 1 if actual == "DRAW" else 0
    flag_away = 1 if actual == "AWAY" else 0
    err_home = abs(flag_home * 10000 - p_home)
    err_draw = abs(flag_draw * 10000 - p_draw)
    err_away = abs(flag_away * 10000 - p_away)
    brier = (err_home * err_home + err_draw * err_draw + err_away * err_away) // 10000
    skill = 10000 - brier // 2
    if skill < 0:
        skill = 0
    return skill


def stats_report(store):
    preds = 0
    evals = 0
    correct = 0
    sum_skill = 0
    sum_conf = 0
    for fid in store.fixtures:
        fixture = store.fixtures[fid]
        if fixture["has_pred"]:
            preds += 1
            sum_conf += max3(fixture["ph"], fixture["pd"], fixture["pa"])
        if fixture["evaluated"]:
            evals += 1
            sum_skill += fixture["skill"]
            if fixture["pick"] == fixture["actual"]:
                correct += 1
    acc = 0
    if evals > 0:
        acc = correct * 10000 // evals
    avg_skill = 0
    if evals > 0:
        avg_skill = sum_skill // evals
    avg_conf = 0
    if preds > 0:
        avg_conf = sum_conf // preds
    return "STATS teams=%d fixtures=%d preds=%d evals=%d correct=%d acc_bp=%d avg_skill=%d avg_conf=%d" % (
        len(store.teams),
        store.fixture_count(),
        preds,
        evals,
        correct,
        acc,
        avg_skill,
        avg_conf,
    )
