import query


def trunc_div(numerator, denominator):
    if denominator == 0:
        return 0
    if numerator >= 0:
        return numerator // denominator
    return -((-numerator) // denominator)


def summarize(state):
    pending, won, lost = query.status_counts(state)
    settled = won + lost
    turnover = 0
    profit = 0
    max_win = 0
    for bet in query.settled_bets(state):
        turnover += bet.stake
        profit += bet.payout - bet.stake
        if bet.payout > max_win:
            max_win = bet.payout
    open_stake = query.open_stake(state)
    avg_stake = turnover // settled if settled > 0 else 0
    roi = trunc_div(profit * 10000, turnover) if turnover > 0 else 0
    win_rate = won * 10000 // settled if settled > 0 else 0
    line = "STATS {} {} {} {} {} {} {} {} {} {} {} {} {}".format(
        state.bankroll,
        len(state.bets),
        pending,
        settled,
        won,
        lost,
        turnover,
        profit,
        roi,
        win_rate,
        avg_stake,
        open_stake,
        max_win,
    )
    return line
