"use strict";

const fs = require("fs");
const parser = require("./parser");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");
const { History } = require("./history");
const { Store } = require("./store");

class Engine {
  constructor() {
    this.store = new Store();
    this.history = new History();
  }

  emit(code, lines) {
    if (code !== null) {
      console.log(`ERR ${code}`);
      return;
    }
    for (const line of lines) {
      console.log(line);
    }
  }

  run(tokens) {
    const cmd = tokens[0];
    if (cmd === "INIT") {
      if (tokens.length !== 2) {
        return ["SYNTAX", []];
      }
      const budget = parser.parse_non_negative(tokens[1]);
      if (budget === null) {
        return ["ARG", []];
      }
      this.store.reset(budget);
      this.history.clear();
      return [null, ["OK"]];
    }
    if (cmd === "ADD_MEMBER") {
      return this.cmd_add_member(tokens);
    }
    if (cmd === "ADD_TASK") {
      return this.cmd_add_task(tokens);
    }
    if (cmd === "ASSIGN") {
      return this.cmd_assign(tokens);
    }
    if (cmd === "START") {
      return this.cmd_start(tokens);
    }
    if (cmd === "COMPLETE") {
      return this.cmd_complete(tokens);
    }
    if (cmd === "UNDO") {
      if (tokens.length !== 1) {
        return ["SYNTAX", []];
      }
      const code = this.history.undo(this.store);
      if (code !== null) {
        return [code, []];
      }
      return [null, ["OK"]];
    }
    if (cmd === "QUERY") {
      return query.dispatch(this.store, tokens.slice(1));
    }
    if (cmd === "RANK") {
      if (tokens.length !== 3) {
        return ["SYNTAX", []];
      }
      const limit = parser.parse_non_negative(tokens[2]);
      if (limit === null) {
        return ["ARG", []];
      }
      return ranking.dispatch(this.store, [tokens[1], limit]);
    }
    if (cmd === "STATS") {
      if (tokens.length !== 1) {
        return ["SYNTAX", []];
      }
      return analytics.stats(this.store);
    }
    return ["UNKNOWN", []];
  }

  cmd_add_member(tokens) {
    if (tokens.length !== 4) {
      return ["SYNTAX", []];
    }
    const ident = parser.parse_ident(tokens[1]);
    const skill = parser.parse_ident(tokens[2]);
    const rate = parser.parse_positive(tokens[3]);
    if (ident === null || skill === null || rate === null) {
      return ["ARG", []];
    }
    const err = mutations.add_member(this.store, ident, skill, rate);
    if (err !== null) {
      return [err, []];
    }
    this.history.record_add_member(ident);
    return [null, [`OK ${ident}`]];
  }

  cmd_add_task(tokens) {
    if (tokens.length !== 6) {
      return ["SYNTAX", []];
    }
    const ident = parser.parse_ident(tokens[1]);
    const skill = parser.parse_ident(tokens[2]);
    const duration = parser.parse_positive(tokens[3]);
    const priority = parser.parse_priority(tokens[4]);
    let dep = tokens[5];
    if (dep !== "-") {
      dep = parser.parse_ident(dep);
    }
    if (ident === null || skill === null || duration === null) {
      return ["ARG", []];
    }
    if (priority === null || dep === null) {
      return ["ARG", []];
    }
    const err = mutations.add_task(this.store, ident, skill, duration, priority, dep);
    if (err !== null) {
      return [err, []];
    }
    this.history.record_add_task(ident);
    return [null, [`OK ${ident}`]];
  }

  cmd_assign(tokens) {
    if (tokens.length !== 3) {
      return ["SYNTAX", []];
    }
    const task_id = parser.parse_ident(tokens[1]);
    const member_id = parser.parse_ident(tokens[2]);
    if (task_id === null || member_id === null) {
      return ["ARG", []];
    }
    const err = mutations.assign(this.store, task_id, member_id);
    if (err !== null) {
      return [err, []];
    }
    this.history.record_assign(task_id, member_id);
    return [null, ["OK"]];
  }

  cmd_start(tokens) {
    if (tokens.length !== 2) {
      return ["SYNTAX", []];
    }
    const task_id = parser.parse_ident(tokens[1]);
    if (task_id === null) {
      return ["ARG", []];
    }
    const err = mutations.start(this.store, task_id);
    if (err !== null) {
      return [err, []];
    }
    const task = this.store.tasks[task_id];
    this.history.record_start(task_id, task.member, task.cost, task.duration);
    return [null, ["OK"]];
  }

  cmd_complete(tokens) {
    if (tokens.length !== 2) {
      return ["SYNTAX", []];
    }
    const task_id = parser.parse_ident(tokens[1]);
    if (task_id === null) {
      return ["ARG", []];
    }
    const err = mutations.complete(this.store, task_id);
    if (err !== null) {
      return [err, []];
    }
    const task = this.store.tasks[task_id];
    this.history.record_complete(task_id, task.member);
    return [null, ["OK"]];
  }
}

function main() {
  const engine = new Engine();
  const text = fs.readFileSync(0, "utf8");
  const rows = text.split("\n");
  for (const row of rows) {
    const tokens = parser.tokenize(row);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const result = engine.run(tokens);
    engine.emit(result[0], result[1]);
  }
  return 0;
}

process.exitCode = main();
