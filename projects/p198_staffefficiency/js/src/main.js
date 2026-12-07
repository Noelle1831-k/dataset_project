const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");
const parser = require("./parser");

function handle(state, tokens, command) {
  if (command === "INIT") {
    parser.requireCount(tokens, 3);
    const budget = parser.parseIntRange(tokens[1], 0, 1000000000);
    const capacity = parser.parseIntRange(tokens[2], 1, 16);
    return { state: store.createState(budget, capacity), output: [`OK INIT ${budget} ${capacity}`] };
  }
  if (state === null) {
    return { state, output: ["ERR NOT_INIT"] };
  }
  if (command === "HIRE") {
    parser.requireCount(tokens, 5);
    const empId = parser.parseIntRange(tokens[1], 1, 1000000000);
    const role = parser.parseWord(tokens[2]);
    const skill = parser.parseIntRange(tokens[3], 0, 100);
    const wage = parser.parseIntRange(tokens[4], 1, 10000);
    mutations.hire(state, empId, role, skill, wage);
    return { state, output: [`OK HIRE ${empId}`] };
  }
  if (command === "ASSIGN") {
    parser.requireCount(tokens, 5);
    const empId = parser.parseIntRange(tokens[1], 1, 1000000000);
    const task = parser.parseWord(tokens[2]);
    const priority = parser.parseIntRange(tokens[3], 1, 5);
    const effort = parser.parseIntRange(tokens[4], 1, 100);
    mutations.assign(state, empId, task, priority, effort);
    return { state, output: [`OK ASSIGN ${empId} ${task} ${priority} ${effort}`] };
  }
  if (command === "FEEDBACK") {
    parser.requireCount(tokens, 3);
    const empId = parser.parseIntRange(tokens[1], 1, 1000000000);
    const delta = parser.parseIntRange(tokens[2], -20, 20);
    const perf = mutations.feedback(state, empId, delta);
    return { state, output: [`OK FEEDBACK ${empId} ${perf}`] };
  }
  if (command === "TRAIN") {
    parser.requireCount(tokens, 3);
    const empId = parser.parseIntRange(tokens[1], 1, 1000000000);
    const program = parser.parseIntRange(tokens[2], 1, 3);
    const skill = mutations.train(state, empId, program);
    return { state, output: [`OK TRAIN ${empId} ${skill} ${state.budget}`] };
  }
  if (command === "FIRE") {
    parser.requireCount(tokens, 2);
    const empId = parser.parseIntRange(tokens[1], 1, 1000000000);
    mutations.fire(state, empId);
    return { state, output: [`OK FIRE ${empId}`] };
  }
  if (command === "TICK") {
    parser.requireCount(tokens, 1);
    const completed = mutations.tick(state);
    return { state, output: [`OK TICK ${state.step} ${state.budget} ${completed}`] };
  }
  if (command === "UNDO") {
    parser.requireCount(tokens, 1);
    const label = history.undo(state);
    if (label === null) {
      return { state, output: ["ERR STATE"] };
    }
    return { state, output: [`OK UNDO ${label}`] };
  }
  if (command === "LIST") {
    parser.requireCount(tokens, 1);
    const records = query.listRecords(state);
    const output = [`OK LIST ${records.length}`];
    for (const record of records) {
      output.push(record);
    }
    return { state, output };
  }
  if (command === "QUERY") {
    parser.requireCount(tokens, 2);
    const role = parser.parseWord(tokens[1]);
    const matches = query.queryRole(state, role);
    const output = [`OK QUERY ${matches.length}`];
    for (const emp of matches) {
      output.push(query.employeeLine(emp));
    }
    return { state, output };
  }
  if (command === "RANK") {
    parser.requireCount(tokens, 2);
    const limit = parser.parseIntRange(tokens[1], 1, 100);
    const entries = ranking.ranked(state, limit);
    const output = [`OK RANK ${entries.length}`];
    let place = 1;
    for (const [emp, score] of entries) {
      output.push(`R ${place} ${emp.id} ${score}`);
      place += 1;
    }
    return { state, output };
  }
  if (command === "STATS") {
    parser.requireCount(tokens, 1);
    return { state, output: [analytics.statsLine(state)] };
  }
  return { state, output: ["ERR CMD"] };
}

function run() {
  const text = fs.readFileSync(0, "utf8");
  let state = null;
  const lines = text.split("\n");
  for (const raw of lines) {
    const line = raw.trim();
    if (line === "") {
      continue;
    }
    const tokens = parser.splitLine(line);
    const command = tokens[0].toUpperCase();
    if (command === "QUIT") {
      try {
        parser.requireCount(tokens, 1);
        console.log("OK QUIT");
      } catch (err) {
        console.log("ERR ARG");
        continue;
      }
      return;
    }
    let result;
    try {
      result = handle(state, tokens, command);
    } catch (err) {
      if (err instanceof parser.ParseError || err instanceof mutations.MutationError) {
        console.log(`ERR ${err.code}`);
        continue;
      }
      throw err;
    }
    state = result.state;
    for (const row of result.output) {
      console.log(row);
    }
  }
}

run();
