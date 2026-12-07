"use strict";

const { buildAthlete } = require("./domain");
const { InputError, parseInteger, parseWord, requireSport } = require("./lexer");
const { createJournal } = require("./journal");
const { renderReport } = require("./metrics");
const { createRegistry } = require("./registry");
const { filterSport, topIds } = require("./search");

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function commit(mutator) {
    journal.record(registry);
    return mutator();
  }

  function sign(tokens) {
    const player = buildAthlete(tokens);
    if (registry.has(player.ident)) throw new InputError("DUPLICATE");
    if (player.salary > registry.getBudget()) throw new InputError("FUNDS");
    return commit(() => {
      registry.debit(player.salary);
      registry.add(player);
      return `OK SIGN id=${player.ident} sport=${player.sport} rating=${player.rating} budget=${registry.getBudget()}`;
    });
  }

  function train(tokens) {
    if (tokens.length !== 2) throw new InputError("BAD_SYNTAX");
    const ident = parseWord(tokens[0], 1, 12);
    const delta = parseInteger(tokens[1], 1, 10);
    const player = registry.get(ident);
    if (player === undefined) throw new InputError("NOT_FOUND");
    const cost = delta * 500;
    if (cost > registry.getBudget()) throw new InputError("FUNDS");
    return commit(() => {
      registry.debit(cost);
      const rating = player.train(delta);
      return `OK TRAIN id=${ident} rating=${rating} sessions=${player.sessions} budget=${registry.getBudget()}`;
    });
  }

  function trade(tokens) {
    if (tokens.length !== 2) throw new InputError("BAD_SYNTAX");
    const ident = parseWord(tokens[0], 1, 12);
    const price = parseInteger(tokens[1], 0, 100000);
    if (!registry.has(ident)) throw new InputError("NOT_FOUND");
    return commit(() => {
      registry.remove(ident);
      registry.credit(price);
      return `OK TRADE id=${ident} price=${price} roster=${registry.size()} budget=${registry.getBudget()}`;
    });
  }

  function match(tokens) {
    if (tokens.length !== 2) throw new InputError("BAD_SYNTAX");
    const sport = requireSport(tokens[0]);
    const opponent = parseInteger(tokens[1], 0, 150);
    const roster = filterSport(registry.all(), sport);
    if (roster.length === 0) throw new InputError("NO_ROSTER");
    const ratings = roster.reduce((total, player) => total + player.rating, 0);
    const sessions = roster.reduce((total, player) => total + player.sessions, 0);
    const power = Math.floor(ratings / roster.length) + Math.min(12, sessions) + Math.min(8, roster.length * 2);
    let outcome = "LOSS";
    let change = -2000;
    if (power > opponent) {
      outcome = "WIN";
      change = 5000;
    } else if (power === opponent) {
      outcome = "DRAW";
      change = 1000;
    }
    const before = registry.getBudget();
    return commit(() => {
      registry.setBudget(Math.max(0, before + change));
      return `MATCH ${outcome} power=${power} opp=${opponent} budget=${registry.getBudget()}`;
    });
  }

  function rollback(tokens) {
    if (tokens.length !== 1) throw new InputError("BAD_SYNTAX");
    const count = parseInteger(tokens[0], 1, 99);
    journal.rollback(registry, count);
    return `OK ROLLBACK n=${count} roster=${registry.size()} budget=${registry.getBudget()}`;
  }

  function report(tokens) {
    if (tokens.length > 2) throw new InputError("BAD_SYNTAX");
    let sport = null;
    let top = 3;
    if (tokens.length >= 1) sport = requireSport(tokens[0]);
    if (tokens.length === 2) top = parseInteger(tokens[1], 1, 10);
    let players = registry.all();
    if (sport !== null) players = filterSport(players, sport);
    return renderReport(players, topIds(players, top), registry.getBudget(), sport || "all");
  }

  const handlers = { SIGN: sign, TRAIN: train, TRADE: trade, MATCH: match, ROLLBACK: rollback, REPORT: report };

  return { registry, journal, dispatch: (command, tokens) => handlers[command](tokens) };
}

module.exports = { createOperationEngine };
