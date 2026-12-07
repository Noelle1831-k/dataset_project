from dataclasses import dataclass, field


@dataclass
class Match:
    mid: str
    home: str
    away: str
    h_odds: int
    d_odds: int
    a_odds: int
    h_form: int
    a_form: int
    result: str = "-"


@dataclass
class Bet:
    bid: str
    mid: str
    outcome: str
    stake: int
    odds: int
    status: str = "PENDING"
    payout: int = 0


@dataclass
class State:
    initialized: bool = False
    initial_bankroll: int = 0
    bankroll: int = 0
    matches: list = field(default_factory=list)
    bets: list = field(default_factory=list)


def new_state():
    return State()


def clone_state(source):
    matches = [Match(**vars(item)) for item in source.matches]
    bets = [Bet(**vars(item)) for item in source.bets]
    return State(
        initialized=source.initialized,
        initial_bankroll=source.initial_bankroll,
        bankroll=source.bankroll,
        matches=matches,
        bets=bets,
    )


def append_match(state, match):
    state.matches.append(match)


def append_bet(state, bet):
    state.bets.append(bet)
