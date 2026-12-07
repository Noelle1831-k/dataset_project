function newState() {
  return {
    initialized: false,
    initialBankroll: 0,
    bankroll: 0,
    matches: [],
    bets: [],
  };
}

function cloneState(source) {
  return {
    initialized: source.initialized,
    initialBankroll: source.initialBankroll,
    bankroll: source.bankroll,
    matches: source.matches.map((item) => ({ ...item })),
    bets: source.bets.map((item) => ({ ...item })),
  };
}

function makeMatch(mid, home, away, hOdds, dOdds, aOdds, hForm, aForm) {
  return {
    mid,
    home,
    away,
    hOdds,
    dOdds,
    aOdds,
    hForm,
    aForm,
    result: "-",
  };
}

function makeBet(bid, mid, outcome, stake, odds) {
  return {
    bid,
    mid,
    outcome,
    stake,
    odds,
    status: "PENDING",
    payout: 0,
  };
}

function appendMatch(state, match) {
  state.matches.push(match);
}

function appendBet(state, bet) {
  state.bets.push(bet);
}

module.exports = {
  newState,
  cloneState,
  makeMatch,
  makeBet,
  appendMatch,
  appendBet,
};
