const parser = require("./parser");
const query = require("./query");
const store = require("./store");

function ready(state) {
  return state.initialized;
}

function applyInit(state, tokens) {
  if (tokens.length !== 2) {
    return { ok: false, message: "ERR SYNTAX" };
  }
  if (state.initialized) {
    return { ok: false, message: "ERR STATE" };
  }
  const amount = parser.positiveInt(tokens[1]);
  if (amount === null) {
    return { ok: false, message: "ERR ARG" };
  }
  if (amount > 1000000000) {
    return { ok: false, message: "ERR RANGE" };
  }
  state.initialized = true;
  state.initialBankroll = amount;
  state.bankroll = amount;
  return { ok: true, message: `OK INIT ${amount}` };
}

function applyMatch(state, tokens) {
  if (!ready(state)) {
    return { ok: false, message: "ERR STATE" };
  }
  if (tokens.length !== 9) {
    return { ok: false, message: "ERR SYNTAX" };
  }
  const mid = tokens[1];
  const home = tokens[2];
  const away = tokens[3];
  if (!parser.validId(mid) || !parser.validTeam(home) || !parser.validTeam(away)) {
    return { ok: false, message: "ERR ARG" };
  }
  const values = tokens.slice(4, 7).map((token) => parser.parseOdds(token));
  const forms = tokens.slice(7, 9).map((token) => parser.parseForm(token));
  if (values.concat(forms).some((value) => value === null)) {
    return { ok: false, message: "ERR RANGE" };
  }
  if (query.findMatch(state, mid) !== null) {
    return { ok: false, message: "ERR DUP" };
  }
  const match = store.makeMatch(mid, home, away, values[0], values[1], values[2], forms[0], forms[1]);
  store.appendMatch(state, match);
  return { ok: true, message: `OK MATCH ${mid}` };
}

function oddsFor(match, outcome) {
  if (outcome === "H") {
    return match.hOdds;
  }
  if (outcome === "D") {
    return match.dOdds;
  }
  return match.aOdds;
}

function applyBet(state, tokens) {
  if (!ready(state)) {
    return { ok: false, message: "ERR STATE" };
  }
  if (tokens.length !== 5) {
    return { ok: false, message: "ERR SYNTAX" };
  }
  const bid = tokens[1];
  const mid = tokens[2];
  const outcome = parser.parseOutcome(tokens[3]);
  const stake = parser.positiveInt(tokens[4]);
  if (!parser.validId(bid) || !parser.validId(mid) || outcome === null || stake === null) {
    return { ok: false, message: "ERR ARG" };
  }
  if (query.findBet(state, bid) !== null) {
    return { ok: false, message: "ERR DUP" };
  }
  const match = query.findMatch(state, mid);
  if (match === null) {
    return { ok: false, message: "ERR NOTFOUND" };
  }
  if (match.result !== "-") {
    return { ok: false, message: "ERR SETTLED" };
  }
  if (stake > state.bankroll) {
    return { ok: false, message: "ERR FUNDS" };
  }
  const odds = oddsFor(match, outcome);
  store.appendBet(state, store.makeBet(bid, mid, outcome, stake, odds));
  state.bankroll -= stake;
  return { ok: true, message: `OK BET ${bid} ${mid} ${outcome} ${stake} ${odds} ${state.bankroll}` };
}

function applySettle(state, tokens) {
  if (!ready(state)) {
    return { ok: false, message: "ERR STATE" };
  }
  if (tokens.length !== 3) {
    return { ok: false, message: "ERR SYNTAX" };
  }
  const mid = tokens[1];
  const result = parser.parseOutcome(tokens[2]);
  if (!parser.validId(mid) || result === null) {
    return { ok: false, message: "ERR ARG" };
  }
  const match = query.findMatch(state, mid);
  if (match === null) {
    return { ok: false, message: "ERR NOTFOUND" };
  }
  if (match.result !== "-") {
    return { ok: false, message: "ERR SETTLED" };
  }
  let settled = 0;
  let wins = 0;
  for (const bet of state.bets) {
    if (bet.mid !== mid || bet.status !== "PENDING") {
      continue;
    }
    settled += 1;
    if (bet.outcome === result) {
      wins += 1;
      bet.status = "WON";
      bet.payout = Math.trunc((bet.stake * bet.odds) / 100);
      state.bankroll += bet.payout;
    } else {
      bet.status = "LOST";
      bet.payout = 0;
    }
  }
  match.result = result;
  return { ok: true, message: `OK SETTLE ${mid} ${result} ${settled} ${wins} ${state.bankroll}` };
}

module.exports = {
  applyInit,
  applyMatch,
  applyBet,
  applySettle,
};
