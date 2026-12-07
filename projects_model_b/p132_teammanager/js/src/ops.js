"use strict";

const {
  ROLES, TACTICS, createState, resetState, requireRange, requireChoice,
  makePlayer, matchOutcome,
} = require("./domain");
const { decodeInt, validIdentity, ProtocolError } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function createEngine() {
  let state = createState();
  let registry = createRegistry(state.players);
  const journal = createJournal();

  function initGuard() {
    if (!state.initialized) {
      throw new ProtocolError("NO_INIT");
    }
  }

  function integer(cmd, key) {
    const value = decodeInt(cmd.get(key, ""));
    if (value === null) {
      throw new ProtocolError("BAD_ARG");
    }
    return value;
  }

  function init(cmd) {
    cmd.only(["budget", "wage_cap"]);
    cmd.require(["budget", "wage_cap"]);
    const budget = requireRange(integer(cmd, "budget"), 0, 1000000);
    const cap = requireRange(integer(cmd, "wage_cap"), 1, 100000);
    state = createState();
    resetState(state, budget, cap);
    registry = createRegistry(state.players);
    journal.clear();
    return [`OK INIT budget=${budget} wage_cap=${cap}`];
  }

  function sign(cmd) {
    initGuard();
    cmd.only(["id", "role", "rating", "wage", "form"]);
    cmd.require(["id", "role", "rating", "wage"]);
    const id = cmd.get("id");
    if (!validIdentity(id)) {
      throw new ProtocolError("BAD_ARG");
    }
    const role = requireChoice(cmd.get("role"), ROLES);
    const rating = requireRange(integer(cmd, "rating"), 0, 100);
    const wage = requireRange(integer(cmd, "wage"), 1, 10000);
    const form = requireRange(decodeInt(cmd.get("form", "50")), 0, 100);
    if (registry.has(id)) {
      throw new ProtocolError("DUP_ID");
    }
    if (registry.totalWage() + wage > state.wageCap) {
      throw new ProtocolError("WAGE_CAP");
    }
    const fee = wage * 2 + rating * 10;
    if (fee > state.budget) {
      throw new ProtocolError("BUDGET");
    }
    journal.record("SIGN", state);
    state.budget -= fee;
    registry.add(makePlayer(id, role, rating, wage, form));
    return [`OK SIGN id=${id} role=${role} rating=${rating} form=${form} wage=${wage} fee=${fee} budget=${state.budget}`];
  }

  function train(cmd) {
    initGuard();
    cmd.only(["id", "points"]);
    cmd.require(["id", "points"]);
    const id = cmd.get("id");
    const player = registry.get(id);
    if (player === undefined) {
      throw new ProtocolError("NOT_FOUND");
    }
    const points = requireRange(integer(cmd, "points"), 1, 10);
    const cost = points * 75;
    if (cost > state.budget) {
      throw new ProtocolError("BUDGET");
    }
    journal.record("TRAIN", state);
    state.budget -= cost;
    player.rating = Math.min(100, player.rating + points);
    player.form = Math.min(100, player.form + points * 2);
    player.trainings += 1;
    return [`OK TRAIN id=${id} points=${points} rating=${player.rating} form=${player.form} cost=${cost} budget=${state.budget}`];
  }

  function match(cmd) {
    initGuard();
    cmd.only(["opponent", "tactic"]);
    cmd.require(["opponent", "tactic"]);
    const opponent = requireRange(integer(cmd, "opponent"), 0, 100);
    const tactic = requireChoice(cmd.get("tactic"), TACTICS);
    if (registry.size() < 3) {
      throw new ProtocolError("EMPTY");
    }
    let totalRating = 0;
    let totalForm = 0;
    for (const player of registry.all()) {
      totalRating += player.rating;
      totalForm += player.form;
    }
    const count = registry.size();
    const power = Math.floor((2 * totalRating + totalForm) / (3 * count));
    const adjustment = { ATTACK: 6, BALANCED: 0, DEFEND: -5 }[tactic];
    const effective = Math.max(0, power + adjustment);
    const margin = effective - opponent;
    const outcome = matchOutcome(margin);
    journal.record("MATCH", state);
    state.tick += 1;
    state.budget += outcome.reward;
    state.points += outcome.points;
    if (outcome.result === "WIN") {
      state.wins += 1;
    } else if (outcome.result === "DRAW") {
      state.draws += 1;
    } else {
      state.losses += 1;
    }
    return [`OK MATCH tick=${state.tick} result=${outcome.result} power=${power} effective=${effective} margin=${margin} tactic=${tactic} reward=${outcome.reward} points=${state.points} budget=${state.budget}`];
  }

  function rollback(cmd) {
    initGuard();
    cmd.only(["steps"]);
    cmd.require(["steps"]);
    const steps = requireRange(integer(cmd, "steps"), 1, 1000);
    state = journal.rewind(steps);
    registry = createRegistry(state.players);
    return [`OK ROLLBACK steps=${steps} tick=${state.tick} budget=${state.budget} players=${registry.size()} points=${state.points}`];
  }

  return { init, sign, train, match, rollback, journal, getState: () => state };
}

module.exports = { createEngine };
