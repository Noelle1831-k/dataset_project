ORDER = {"H": 0, "D": 1, "A": 2}


def prediction(match):
    raw_h = 100000000 // match.h_odds
    raw_d = 100000000 // match.d_odds
    raw_a = 100000000 // match.a_odds
    weight_h = raw_h * 2 + match.h_form * 100
    weight_d = raw_d * 3
    weight_a = raw_a * 2 + match.a_form * 100
    total = weight_h + weight_d + weight_a
    p_home = weight_h * 10000 // total
    p_draw = weight_d * 10000 // total
    p_away = 10000 - p_home - p_draw
    return p_home, p_draw, p_away


def build_candidates(probabilities, match):
    odds = {"H": match.h_odds, "D": match.d_odds, "A": match.a_odds}
    result = []
    for outcome in ("H", "D", "A"):
        prob = probabilities[ORDER[outcome]]
        ev = prob * odds[outcome] // 10000
        result.append({"out": outcome, "prob": prob, "odds": odds[outcome], "ev": ev})
    return result


def rank_candidates(candidates):
    return sorted(
        candidates,
        key=lambda item: (-item["ev"], -item["prob"], ORDER[item["out"]]),
    )


def best_candidate(candidates):
    ordered = rank_candidates(candidates)
    return ordered[0] if ordered else None
