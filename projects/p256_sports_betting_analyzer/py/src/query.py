def find_match(state, mid):
    for match in state.matches:
        if match.mid == mid:
            return match
    return None


def find_bet(state, bid):
    for bet in state.bets:
        if bet.bid == bid:
            return bet
    return None


def pending_for_match(state, mid):
    result = []
    for bet in state.bets:
        if bet.mid == mid and bet.status == "PENDING":
            result.append(bet)
    return result


def status_counts(state):
    pending = 0
    won = 0
    lost = 0
    for bet in state.bets:
        if bet.status == "PENDING":
            pending += 1
        elif bet.status == "WON":
            won += 1
        else:
            lost += 1
    return pending, won, lost


def open_stake(state):
    total = 0
    for bet in state.bets:
        if bet.status == "PENDING":
            total += bet.stake
    return total


def settled_bets(state):
    result = []
    for bet in state.bets:
        if bet.status != "PENDING":
            result.append(bet)
    return result
