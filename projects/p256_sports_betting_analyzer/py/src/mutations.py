import parser
import query
from store import Match, Bet


def _ready(state):
    return state.initialized


def apply_init(state, tokens):
    if len(tokens) != 2:
        return False, "ERR SYNTAX"
    if state.initialized:
        return False, "ERR STATE"
    amount = parser.positive_int(tokens[1])
    if amount is None:
        return False, "ERR ARG"
    if amount > 1000000000:
        return False, "ERR RANGE"
    state.initialized = True
    state.initial_bankroll = amount
    state.bankroll = amount
    return True, f"OK INIT {amount}"


def apply_match(state, tokens):
    if not _ready(state):
        return False, "ERR STATE"
    if len(tokens) != 9:
        return False, "ERR SYNTAX"
    mid, home, away = tokens[1], tokens[2], tokens[3]
    if not parser.valid_id(mid) or not parser.valid_team(home) or not parser.valid_team(away):
        return False, "ERR ARG"
    values = [parser.parse_odds(token) for token in tokens[4:7]]
    forms = [parser.parse_form(token) for token in tokens[7:9]]
    if any(value is None for value in values + forms):
        return False, "ERR RANGE"
    if query.find_match(state, mid) is not None:
        return False, "ERR DUP"
    item = Match(mid, home, away, values[0], values[1], values[2], forms[0], forms[1])
    state.matches.append(item)
    return True, f"OK MATCH {mid}"


def _odds_for(match, outcome):
    if outcome == "H":
        return match.h_odds
    if outcome == "D":
        return match.d_odds
    return match.a_odds


def apply_bet(state, tokens):
    if not _ready(state):
        return False, "ERR STATE"
    if len(tokens) != 5:
        return False, "ERR SYNTAX"
    bid, mid = tokens[1], tokens[2]
    outcome = parser.parse_outcome(tokens[3])
    stake = parser.positive_int(tokens[4])
    if not parser.valid_id(bid) or not parser.valid_id(mid) or outcome is None or stake is None:
        return False, "ERR ARG"
    if query.find_bet(state, bid) is not None:
        return False, "ERR DUP"
    match = query.find_match(state, mid)
    if match is None:
        return False, "ERR NOTFOUND"
    if match.result != "-":
        return False, "ERR SETTLED"
    if stake > state.bankroll:
        return False, "ERR FUNDS"
    odds = _odds_for(match, outcome)
    state.bets.append(Bet(bid, mid, outcome, stake, odds))
    state.bankroll -= stake
    return True, f"OK BET {bid} {mid} {outcome} {stake} {odds} {state.bankroll}"


def apply_settle(state, tokens):
    if not _ready(state):
        return False, "ERR STATE"
    if len(tokens) != 3:
        return False, "ERR SYNTAX"
    mid = tokens[1]
    result = parser.parse_outcome(tokens[2])
    if not parser.valid_id(mid) or result is None:
        return False, "ERR ARG"
    match = query.find_match(state, mid)
    if match is None:
        return False, "ERR NOTFOUND"
    if match.result != "-":
        return False, "ERR SETTLED"
    settled = 0
    wins = 0
    for bet in state.bets:
        if bet.mid != mid or bet.status != "PENDING":
            continue
        settled += 1
        if bet.outcome == result:
            wins += 1
            bet.status = "WON"
            bet.payout = bet.stake * bet.odds // 100
            state.bankroll += bet.payout
        else:
            bet.status = "LOST"
            bet.payout = 0
    match.result = result
    return True, f"OK SETTLE {mid} {result} {settled} {wins} {state.bankroll}"
