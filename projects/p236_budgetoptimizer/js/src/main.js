"use strict";

const fs = require("fs");
const P = require("./parser");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const { Store } = require("./store");

class Engine {
  constructor() {
    this.state = new Store();
  }

  doOptimize(toks) {
    const target = P.toCents(toks[1]);
    if (target === null) {
      return P.ERR_SYNTAX;
    }
    if (target <= 0) {
      return P.ERR_DOMAIN;
    }
    const expenses = this.state.expenses();
    const [chosen, acc] = ranking.greedyCut(expenses, target);
    const total = this.state.expenseTotal();
    if (chosen === null) {
      return "OPT IMPOSSIBLE " + acc;
    }
    const out = ["OPT " + chosen.length + " " + acc + " " + (total - acc)];
    for (const entry of chosen) {
      out.push(entry.id + " " + entry.cat + " " + entry.cents);
    }
    return out.join("\n");
  }

  run(line) {
    const toks = P.tokenize(line);
    if (toks.length === 0) {
      return null;
    }
    const cmd = toks[0];
    if (!P.COMMANDS.includes(cmd)) {
      return P.ERR_SYNTAX;
    }
    const err = P.arityError(cmd, toks);
    if (err !== null) {
      return err;
    }
    if (cmd === "INCOME") {
      return mutations.doIncome(this.state, toks);
    } else if (cmd === "EXPENSE") {
      return mutations.doExpense(this.state, toks);
    } else if (cmd === "DEL") {
      return mutations.doDel(this.state, toks);
    } else if (cmd === "SETGOAL") {
      return mutations.doSetGoal(this.state, toks);
    } else if (cmd === "LIST") {
      return query.doList(this.state, toks);
    } else if (cmd === "REPORT") {
      return analytics.report(this.state);
    } else if (cmd === "OPTIMIZE") {
      return this.doOptimize(toks);
    } else if (cmd === "SUGGEST") {
      return analytics.suggest(this.state, toks);
    } else if (cmd === "UNDO") {
      return history.undo(this.state);
    }
    return analytics.stats(this.state);
  }
}

function main() {
  const eng = new Engine();
  const buf = fs.readFileSync(0, "utf8");
  for (const raw of buf.split("\n")) {
    const line = raw.trim();
    if (line === "") {
      continue;
    }
    if (line.split(/\s+/)[0] === "QUIT") {
      break;
    }
    const result = eng.run(line);
    if (result !== null) {
      process.stdout.write(result + "\n");
    }
  }
}

main();
