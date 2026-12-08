"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");
const { filterTanks, rankTanks, rangeBetween } = require("./search");
const { rankingLines, summaryLines } = require("./metrics");

function createEngine() {
  const repo = createRegistry();
  const journal = createJournal();

  function fail(code) {
    return ["ERR " + code];
  }

  function execute(command, tokens) {
    if (command === "INIT") return applyInit(tokens);
    if (command === "REGISTER") return applyRegister(tokens);
    if (command === "MOVE") return applyMove(tokens);
    if (command === "FIRE") return applyFire(tokens);
    if (command === "FILTER") return applyFilter(tokens);
    if (command === "UNDO") return applyUndo(tokens);
    if (command === "REPORT") return applyReport(tokens);
    return fail("UNKNOWN_CMD");
  }

  function applyInit(tokens) {
    const parsed = lexer.decodeArgs(tokens, new Set(["size"]), ["size"]);
    if (parsed.error) return fail(parsed.error);
    const size = lexer.parseIntValue(parsed.args.size, 2, 200);
    if (size === null) return fail("BAD_ARG");
    repo.reset(size);
    journal.clear();
    return ["OK INIT size=" + size];
  }

  function applyRegister(tokens) {
    const keys = ["id", "kind", "x", "y"];
    const parsed = lexer.decodeArgs(tokens, new Set(keys), keys);
    if (parsed.error) return fail(parsed.error);
    if (!repo.isReady()) return fail("NO_ARENA");
    const ident = lexer.parseIdent(parsed.args.id);
    const kind = lexer.parseKind(parsed.args.kind);
    const x = lexer.parseIntValue(parsed.args.x, 0, repo.getSize() - 1);
    const y = lexer.parseIntValue(parsed.args.y, 0, repo.getSize() - 1);
    if (ident === null || kind === null || x === null || y === null) return fail("BAD_ARG");
    if (repo.get(ident) !== undefined) return fail("DUPLICATE");
    const tank = domain.createTank(ident, kind, x, y);
    const frame = repo.snapshot();
    repo.add(tank);
    journal.record(frame);
    return ["OK REGISTER id=" + ident + " kind=" + kind + " hp=" + tank.hp];
  }

  function applyMove(tokens) {
    const keys = ["id", "dx", "dy"];
    const parsed = lexer.decodeArgs(tokens, new Set(keys), keys);
    if (parsed.error) return fail(parsed.error);
    if (!repo.isReady()) return fail("NO_ARENA");
    const ident = lexer.parseIdent(parsed.args.id);
    const dx = lexer.parseIntValue(parsed.args.dx, -10, 10);
    const dy = lexer.parseIntValue(parsed.args.dy, -10, 10);
    if (ident === null || dx === null || dy === null) return fail("BAD_ARG");
    const tank = repo.get(ident);
    if (tank === undefined) return fail("NOT_FOUND");
    if (!tank.alive) return fail("DEAD");
    const steps = Math.abs(dx) + Math.abs(dy);
    if (steps === 0 || steps > tank.speed) return fail("BAD_MOVE");
    const frame = repo.snapshot();
    tank.x = Math.min(Math.max(tank.x + dx, 0), repo.getSize() - 1);
    tank.y = Math.min(Math.max(tank.y + dy, 0), repo.getSize() - 1);
    const turn = repo.advance();
    journal.record(frame);
    return ["OK MOVE id=" + ident + " x=" + tank.x + " y=" + tank.y + " turn=" + turn];
  }

  function applyFire(tokens) {
    const parsed = lexer.decodeArgs(tokens, new Set(["id", "target"]), ["id", "target"]);
    if (parsed.error) return fail(parsed.error);
    if (!repo.isReady()) return fail("NO_ARENA");
    const ident = lexer.parseIdent(parsed.args.id);
    const targetId = lexer.parseIdent(parsed.args.target);
    if (ident === null || targetId === null) return fail("BAD_ARG");
    const attacker = repo.get(ident);
    const target = repo.get(targetId);
    if (attacker === undefined || target === undefined) return fail("NOT_FOUND");
    if (ident === targetId) return fail("SELF");
    if (!attacker.alive || !target.alive) return fail("DEAD");
    const distance = rangeBetween(attacker, target);
    if (distance > 6) return fail("RANGE");
    const frame = repo.snapshot();
    const damage = attacker.power + 2 * (6 - distance);
    target.hp = Math.max(0, target.hp - damage);
    target.alive = target.hp > 0;
    attacker.shots += 1;
    if (target.alive) {
      attacker.score += damage;
    } else {
      attacker.kills += 1;
      attacker.score += 100 + target.maxHp;
    }
    const turn = repo.advance();
    journal.record(frame);
    return ["OK FIRE attacker=" + ident + " target=" + targetId + " damage=" + damage +
      " target_hp=" + target.hp + " destroyed=" + (target.alive ? "false" : "true") +
      " turn=" + turn];
  }

  function applyFilter(tokens) {
    const parsed = lexer.decodeArgs(tokens, new Set(["kind", "alive"]), []);
    if (parsed.error) return fail(parsed.error);
    if (!repo.isReady()) return fail("NO_ARENA");
    const kind = Object.prototype.hasOwnProperty.call(parsed.args, "kind")
      ? lexer.parseKind(parsed.args.kind) : null;
    let aliveOnly = true;
    if (Object.prototype.hasOwnProperty.call(parsed.args, "alive")) {
      aliveOnly = lexer.parseBool(parsed.args.alive);
    }
    const hasKind = Object.prototype.hasOwnProperty.call(parsed.args, "kind");
    const hasAlive = Object.prototype.hasOwnProperty.call(parsed.args, "alive");
    if ((hasKind && kind === null) || aliveOnly === null) return fail("BAD_ARG");
    if (!hasKind && !hasAlive) return fail("BAD_ARG");
    const rows = filterTanks(repo.all(), kind, aliveOnly);
    return rows.map(domain.renderTank).concat(["OK FILTER count=" + rows.length]);
  }

  function applyUndo(tokens) {
    const parsed = lexer.decodeArgs(tokens, new Set(["steps"]), ["steps"]);
    if (parsed.error) return fail(parsed.error);
    if (!repo.isReady()) return fail("NO_ARENA");
    const steps = lexer.parseIntValue(parsed.args.steps, 1, 4096);
    if (steps === null) return fail("BAD_ARG");
    const state = journal.rewind(steps);
    if (state === null) return fail("NO_HISTORY");
    repo.restore(state);
    return ["OK UNDO steps=" + steps + " turn=" + repo.getTurn() + " tanks=" + repo.count()];
  }

  function applyReport(tokens) {
    const parsed = lexer.decodeArgs(tokens, new Set(["mode", "top"]), ["mode"]);
    if (parsed.error) return fail(parsed.error);
    if (!repo.isReady()) return fail("NO_ARENA");
    const mode = parsed.args.mode.toLowerCase();
    if (mode === "summary") {
      if (Object.prototype.hasOwnProperty.call(parsed.args, "top")) return fail("BAD_ARG");
      return summaryLines(repo).concat(["OK REPORT mode=summary"]);
    }
    if (mode === "ranking") {
      const top = Object.prototype.hasOwnProperty.call(parsed.args, "top")
        ? lexer.parseIntValue(parsed.args.top, 1, 10) : 3;
      if (top === null) return fail("BAD_ARG");
      const rows = rankTanks(repo.all(), top);
      return rankingLines(rows).concat(["OK REPORT mode=ranking count=" + rows.length]);
    }
    return fail("BAD_ARG");
  }

  return { execute, repo, journal };
}

module.exports = { createEngine };
