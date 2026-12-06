from analytics import aggregate_players


def rank_players(store, metric, top_n):
    players = list(aggregate_players(store.active()).values())
    eligible = [agg for agg in players if agg["attempts"] >= 3]
    if metric == 0:
        eligible.sort(key=lambda agg: (-agg["acc_bp"], -agg["attempts"], agg["player"]))
    elif metric == 1:
        eligible.sort(
            key=lambda agg: (
                -agg["points"],
                -agg["acc_bp"],
                -agg["attempts"],
                agg["player"],
            )
        )
    else:
        eligible.sort(key=lambda agg: (-agg["attempts"], -agg["points"], agg["player"]))
    shown = min(top_n, len(eligible))
    for index in range(shown):
        agg = eligible[index]
        print(
            "RANK {} {} {} {} {}".format(
                index + 1,
                agg["player"],
                agg["acc_bp"],
                agg["points"],
                agg["attempts"],
            )
        )
    print("RANK_END {}".format(shown))
    return shown
