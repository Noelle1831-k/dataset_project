"use strict";
const { tokenize, parsePairs, onlyKeys, parseInteger, bounded, LexError } = require("./lexer");
const { resetGame, uninitializedGame, clampReputation } = require("./domain");
const { createRepository } = require("./registry");

function createEngine() {
  let game = uninitializedGame();

  function parseCount(tokens) {
    if (tokens.length === 1 && !tokens[0].includes("=")) return parseInteger(tokens[0]);
    const pairs = parsePairs(tokens);
    onlyKeys(pairs, ["n"]);
    return parseInteger(pairs.n || "");
  }

  function applyInit(tokens, journal) {
    const pairs = parsePairs(tokens);
    onlyKeys(pairs, ["budget", "seats"]);
    const budget = bounded(pairs, "budget", 0, 10000000);
    const seats = bounded(pairs, "seats", 1, 100);
    game = resetGame(budget, seats);
    journal.start(budget, seats);
    return `OK INIT budget=${budget} seats=${seats}`;
  }

  function applyStaff(tokens, journal, record) {
    if (!game.initialized) throw new LexError("NO_INIT");
    if (!tokens.length) throw new LexError("SYNTAX");
    const action = tokens[0].toUpperCase();
    const pairs = parsePairs(tokens.slice(1));
    const repo = createRepository(game);
    const id = pairs.id || "";
    if (action === "REMOVE") {
      onlyKeys(pairs, ["id"]);
      repo.removeStaff(id);
      if (record) journal.record(["STAFF", ...tokens]);
      return `OK STAFF_REMOVE id=${id} total=${game.staff.length}`;
    }
    if (action !== "ADD") throw new LexError("BAD_ARG");
    onlyKeys(pairs, ["id", "skill", "wage"]);
    const skill = bounded(pairs, "skill", 0, 100);
    const wage = bounded(pairs, "wage", 0, 1000);
    repo.addStaff(id, skill, wage);
    if (record) journal.record(["STAFF", ...tokens]);
    return `OK STAFF_ADD id=${id} total=${game.staff.length}`;
  }

  function applyMenu(tokens, journal, record) {
    if (!game.initialized) throw new LexError("NO_INIT");
    if (!tokens.length) throw new LexError("SYNTAX");
    const action = tokens[0].toUpperCase();
    const pairs = parsePairs(tokens.slice(1));
    const repo = createRepository(game);
    const id = pairs.id || "";
    if (action === "REMOVE") {
      onlyKeys(pairs, ["id"]);
      repo.removeMenu(id);
      if (record) journal.record(["MENU", ...tokens]);
      return `OK MENU_REMOVE id=${id} total=${game.menu.length}`;
    }
    if (action !== "ADD") throw new LexError("BAD_ARG");
    onlyKeys(pairs, ["id", "price", "cost", "quality"]);
    const price = bounded(pairs, "price", 1, 1000);
    const cost = bounded(pairs, "cost", 0, 1000);
    const quality = bounded(pairs, "quality", 0, 100);
    repo.addMenu(id, price, cost, quality);
    if (record) journal.record(["MENU", ...tokens]);
    return `OK MENU_ADD id=${id} total=${game.menu.length}`;
  }

  function applyStep(tokens, journal, record) {
    if (!game.initialized) throw new LexError("NO_INIT");
    const count = parseCount(tokens);
    if (count < 1 || count > 30) throw new LexError("RANGE");
    if (!game.staff.length || !game.menu.length) throw new LexError("EMPTY");
    const repo = createRepository(game);
    for (let offset = 0; offset < count; offset += 1) {
      const stamp = game.tick + offset + 1;
      const demand = 10 + Math.floor(game.reputation / 50) + ((stamp * 7) % 13);
      const capacity = game.seats + Math.floor(repo.skillTotal() / 25);
      const served = Math.min(demand, capacity);
      const quality = Math.floor(game.menu.reduce((sum, item) => sum + item.quality, 0) / game.menu.length);
      const wages = repo.wages();
      let sales = 0;
      let food = 0;
      for (let slot = 0; slot < served; slot += 1) {
        const dish = game.menu[(stamp + slot) % game.menu.length];
        dish.sold += 1;
        dish.revenue += dish.price;
        dish.foodCost += dish.cost;
        sales += dish.price;
        food += dish.cost;
      }
      game.revenue += sales;
      game.cost += food + wages;
      game.budget += sales - food - wages;
      game.served += served;
      game.turned += demand - served;
      if (quality >= 75) game.reputation += 3;
      else if (quality >= 50) game.reputation += 1;
      else game.reputation -= 2;
      if (demand - served > Math.floor(capacity / 2)) game.reputation -= 1;
      game.reputation = clampReputation(game.reputation);
      game.tick = stamp;
    }
    if (record) journal.record(["STEP", `n=${count}`]);
    return `OK STEP tick=${game.tick} served=${game.served} turned=${game.turned} budget=${game.budget} reputation=${game.reputation}`;
  }

  function restore(journal) {
    const [budget, seats] = journal.baseline();
    game = resetGame(budget, seats);
    for (const event of journal.getEvents()) handle(event.slice(), journal, false);
  }

  function applyRollback(tokens, journal) {
    if (!game.initialized) throw new LexError("NO_INIT");
    const count = parseCount(tokens);
    const remaining = journal.rollback(count);
    restore(journal);
    return `OK ROLLBACK n=${count} events=${remaining} tick=${game.tick}`;
  }

  function handle(tokens, journal, record = true) {
    if (!tokens.length) return null;
    const command = tokens[0].toUpperCase();
    if (command === "INIT") return applyInit(tokens.slice(1), journal);
    if (command === "STAFF") return applyStaff(tokens.slice(1), journal, record);
    if (command === "MENU") return applyMenu(tokens.slice(1), journal, record);
    if (command === "STEP") return applyStep(tokens.slice(1), journal, record);
    if (command === "ROLLBACK") return applyRollback(tokens.slice(1), journal);
    throw new LexError("SYNTAX");
  }
  return { handle, get game() { return game; } };
}

module.exports = { createEngine };
