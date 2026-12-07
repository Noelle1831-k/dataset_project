const fs = require("fs");
const analytics = require("./analytics");
const historyModule = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const { Store } = require("./store");

class Engine {
  constructor() {
    this.store = new Store();
    this.history = new historyModule.History();
  }

  attempt(fn, args, success) {
    this.history.record(this.store);
    const err = fn(this.store, args);
    if (err) {
      this.store = this.history.undo();
      return [err];
    }
    return [success];
  }

  queryCommand(args) {
    if (args.length === 0) return ["ERR SYNTAX"];
    const mode = args[0].toUpperCase();
    if (mode === "RANK") {
      if (args.length !== 2) return ["ERR SYNTAX"];
      const result = ranking.rankJobs(this.store, args[1]);
      return result.err ? [result.err] : ranking.renderRanked(result.jobs);
    }
    if (mode === "STATS") {
      if (args.length !== 1) return ["ERR SYNTAX"];
      return [analytics.renderStats(analytics.computeStats(this.store))];
    }
    const result = query.filterJobs(this.store, args);
    return result.err ? [result.err] : query.renderJobs(result.jobs);
  }

  plan(args) {
    if (args.length !== 2) return ["ERR SYNTAX"];
    const day = parser.parseIntToken(args[0], 0, 100000);
    if (day.err) return [day.err];
    const capacity = parser.parseIntToken(args[1], 0, 10000000);
    if (capacity.err) return [capacity.err];
    this.history.record(this.store);
    const result = mutations.planJobs(this.store, day.value, capacity.value);
    const lines = ["PLAN " + result.runs.length + " " + result.used + " " +
      (capacity.value - result.used)];
    for (const job of result.runs) {
      lines.push("RUN " + job.id + " " + job.name + " " + job.size);
    }
    return lines;
  }

  execute(line) {
    const parsed = parser.parseLine(line);
    if (parsed === null) return { lines: [], stop: false };
    const cmd = parsed.cmd;
    const args = parsed.args;
    if (cmd === "QUIT") return { lines: [], stop: true };
    if (cmd === "ADD") {
      if (parser.requireArgs(args, 6)) return { lines: ["ERR SYNTAX"], stop: false };
      const id = parser.parseIntToken(args[0], 1, 1000000);
      if (id.err) return { lines: [id.err], stop: false };
      return { lines: this.attempt(mutations.addJob, args, "ADDED " + id.value),
        stop: false };
    }
    if (cmd === "UPDATE") {
      if (parser.requireArgs(args, 3)) return { lines: ["ERR SYNTAX"], stop: false };
      const id = parser.parseIntToken(args[0], 1, 1000000);
      if (id.err) return { lines: [id.err], stop: false };
      return { lines: this.attempt(mutations.updateJob, args, "UPDATED " + id.value),
        stop: false };
    }
    if (cmd === "DELETE") {
      if (parser.requireArgs(args, 1)) return { lines: ["ERR SYNTAX"], stop: false };
      const id = parser.parseIntToken(args[0], 1, 1000000);
      if (id.err) return { lines: [id.err], stop: false };
      return { lines: this.attempt(mutations.deleteJob, args, "DELETED " + id.value),
        stop: false };
    }
    if (cmd === "TOGGLE") {
      if (parser.requireArgs(args, 1)) return { lines: ["ERR SYNTAX"], stop: false };
      const id = parser.parseIntToken(args[0], 1, 1000000);
      if (id.err) return { lines: [id.err], stop: false };
      const success = "TOGGLED " + id.value;
      const lines = this.attempt(mutations.toggleJob, args, success);
      if (lines[0] === success) {
        const job = this.store.find(id.value);
        lines[0] += " " + job.enabled;
      }
      return { lines: lines, stop: false };
    }
    if (cmd === "UNDO") {
      if (args.length !== 0) return { lines: ["ERR SYNTAX"], stop: false };
      const restored = this.history.undo();
      if (restored === null) return { lines: ["ERR NO_HISTORY"], stop: false };
      this.store = restored;
      return { lines: ["UNDO OK"], stop: false };
    }
    if (cmd === "QUERY") return { lines: this.queryCommand(args), stop: false };
    if (cmd === "PLAN") return { lines: this.plan(args), stop: false };
    return { lines: ["ERR SYNTAX"], stop: false };
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const engine = new Engine();
  const rows = input.split(/\r?\n/);
  for (const row of rows) {
    const result = engine.execute(row);
    for (const line of result.lines) console.log(line);
    if (result.stop) break;
  }
}

main();

module.exports = { Engine };
