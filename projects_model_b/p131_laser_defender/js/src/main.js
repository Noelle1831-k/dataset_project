"use strict";
// Command router and stdin-to-stdout console loop.

const fs = require("fs");
const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");
const ops = require("./ops");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");
const { MODES, REPORTS } = domain;

function commit(state, journal, held, result) {
  if (result.error) return result;
  journal.push(held);
  for (const line of result.lines) journal.note(line);
  return result;
}

function dispatch(state, journal, tokens) {
  const cmd = tokens[0].toUpperCase();
  if (cmd === "EXIT" || cmd === "QUIT") return { state, journal, lines: ["BYE"], stop: true };
  if (cmd === "INIT") {
    const usage = lexer.need(tokens, 3, "INIT <sector> <difficulty>");
    if (usage) return { state, journal, lines: [usage], stop: false };
    const parsed = lexer.decodeInt(tokens[2], 1, 5, "difficulty");
    if (!lexer.validName(tokens[1])) return { state, journal, lines: ["ERR SYNTAX sector invalid"], stop: false };
    if (parsed.error) return { state, journal, lines: [parsed.error], stop: false };
    const fresh = domain.resetState(tokens[1], parsed.value);
    return { state: fresh, journal: createJournal(), lines:
      [`OK INIT sector=${tokens[1]} difficulty=${parsed.value} hull=100 shield=0 tick=0`], stop: false };
  }
  if (!domain.isActive(state)) return { state, journal, lines: ["ERR STATE arena unavailable"], stop: false };
  if (cmd === "SPAWN") {
    const usage = lexer.need(tokens, 6, "SPAWN <id> <hp> <armor> <lane> <speed>");
    if (usage) return { state, journal, lines: [usage], stop: false };
    if (!lexer.validName(tokens[1])) return { state, journal, lines: ["ERR SYNTAX id invalid"], stop: false };
    const hp = lexer.decodeInt(tokens[2], 1, 200, "hp");
    const armor = lexer.decodeInt(tokens[3], 0, 50, "armor");
    const lane = lexer.decodeInt(tokens[4], 0, 7, "lane");
    const speed = lexer.decodeInt(tokens[5], 1, 10, "speed");
    const first = hp.error || armor.error || lane.error || speed.error;
    if (first) return { state, journal, lines: [first], stop: false };
    const result = commit(state, journal, domain.cloneState(state),
      ops.spawn(state, tokens[1], hp.value, armor.value, lane.value, speed.value));
    return { state, journal, lines: result.error ? [result.error] : result.lines, stop: false };
  }
  if (cmd === "FIRE") {
    const usage = lexer.need(tokens, 4, "FIRE <id> <power> <FOCUS|SPREAD>");
    if (usage) return { state, journal, lines: [usage], stop: false };
    const power = lexer.decodeInt(tokens[2], 1, 20, "power");
    if (power.error) return { state, journal, lines: [power.error], stop: false };
    const word = lexer.upperWord(tokens[3], ["FOCUS", "SPREAD"]);
    if (word.error) return { state, journal, lines: [word.error], stop: false };
    const result = commit(state, journal, domain.cloneState(state),
      ops.fire(state, tokens[1], power.value, word.word === "FOCUS"));
    return { state, journal, lines: result.error ? [result.error] : result.lines, stop: false };
  }
  if (cmd === "SHIELD") {
    const usage = lexer.need(tokens, 3, "SHIELD <RAISE|DEFLECT|RECHARGE> <amount>");
    if (usage) return { state, journal, lines: [usage], stop: false };
    const word = lexer.upperWord(tokens[1], MODES);
    const amount = lexer.decodeInt(tokens[2], 1, 50, "amount");
    if (word.error || amount.error) return { state, journal, lines: [word.error || amount.error], stop: false };
    const result = commit(state, journal, domain.cloneState(state), ops.shield(state, word.word, amount.value));
    return { state, journal, lines: result.error ? [result.error] : result.lines, stop: false };
  }
  if (cmd === "TICK") {
    const usage = lexer.need(tokens, 2, "TICK <n>");
    if (usage) return { state, journal, lines: [usage], stop: false };
    const count = lexer.decodeInt(tokens[1], 1, 50, "ticks");
    if (count.error) return { state, journal, lines: [count.error], stop: false };
    const result = commit(state, journal, domain.cloneState(state), ops.tick(state, count.value));
    return { state, journal, lines: result.error ? [result.error] : result.lines, stop: false };
  }
  if (cmd === "UNDO") {
    const usage = lexer.need(tokens, 2, "UNDO <n>");
    if (usage) return { state, journal, lines: [usage], stop: false };
    const count = lexer.decodeInt(tokens[1], 1, 20, "steps");
    if (count.error) return { state, journal, lines: [count.error], stop: false };
    const result = journal.rollback(state, count.value);
    if (result.actual === 0) return { state, journal, lines: ["ERR EMPTY no snapshots"], stop: false };
    result.state.undoOps = state.undoOps + 1;
    return { state: result.state, journal, lines:
      [`OK UNDO steps=${result.actual} tick=${result.state.tick} score=${result.state.score}`], stop: false };
  }
  if (cmd === "REPORT") {
    const usage = lexer.need(tokens, 2, "REPORT <" + REPORTS.join("|") + ">");
    if (usage) return { state, journal, lines: [usage], stop: false };
    const word = lexer.upperWord(tokens[1], REPORTS);
    if (word.error) return { state, journal, lines: [word.error], stop: false };
    let lines;
    if (word.word === "STATE") lines = [metrics.formatState(state)];
    else if (word.word === "SCORE") lines = [metrics.formatScore(state)];
    else if (word.word === "STATS") lines = [metrics.formatStats(state)];
    else if (word.word === "LANES") lines = metrics.formatLanes(createRegistry(state).laneRows());
    else lines = journal.recent();
    return { state, journal, lines, stop: false };
  }
  return { state, journal, lines: ["ERR SYNTAX unknown command " + tokens[0]], stop: false };
}

function main() {
  let state = domain.createState();
  let journal = createJournal();
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split(/\r?\n/)) {
    const parsed = lexer.tokenize(raw);
    if (parsed.tokens === null) continue;
    const outcome = dispatch(state, journal, parsed.tokens);
    state = outcome.state;
    journal = outcome.journal;
    if (outcome.lines.length) process.stdout.write(outcome.lines.join("\n") + "\n");
    if (outcome.stop) break;
  }
  return 0;
}

if (require.main === module) process.exitCode = main();
module.exports = { dispatch, main };
