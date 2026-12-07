"use strict";

const {
  BUDGET_MAX, DEADLINE_MAX, buildProject, applyUpdate, deriveStatus, riskScore,
} = require("./domain");
const { CliError, decodeId, decodeInt } = require("./lexer");

function createOperationEngine(registry, journal) {
  const engine = {};
  engine.register = function register(tokens) {
    if (tokens.length !== 3) {
      throw new CliError("SYNTAX");
    }
    const ident = decodeId(tokens[0]);
    const budget = decodeInt(tokens[1], 1, BUDGET_MAX);
    const deadline = decodeInt(tokens[2], 0, DEADLINE_MAX);
    if (registry.contains(ident)) {
      throw new CliError("EXISTS");
    }
    const project = buildProject(ident, budget, deadline);
    registry.add(project);
    journal.recordRegister(ident);
    return ["OK REGISTER id=" + ident + " status=" + deriveStatus(project)];
  };
  engine.update = function update(tokens) {
    if (tokens.length !== 3) {
      throw new CliError("SYNTAX");
    }
    const ident = decodeId(tokens[0]);
    const progressDelta = decodeInt(tokens[1], -10000, 10000);
    const spendDelta = decodeInt(tokens[2], -BUDGET_MAX, BUDGET_MAX);
    const project = registry.get(ident);
    journal.recordSnapshot("update", project);
    const updated = applyUpdate(project, progressDelta, spendDelta);
    registry.replace(updated);
    return ["OK UPDATE id=" + ident + " progress=" + updated.progress +
      " spent=" + updated.spent + " status=" + deriveStatus(updated) +
      " risk=" + riskScore(updated)];
  };
  engine.remove = function remove(tokens) {
    if (tokens.length !== 1) {
      throw new CliError("SYNTAX");
    }
    const ident = decodeId(tokens[0]);
    const project = registry.get(ident);
    journal.recordSnapshot("remove", project);
    registry.remove(ident);
    return ["OK REMOVE id=" + ident];
  };
  engine.rollback = function rollback(tokens) {
    if (tokens.length !== 1) {
      throw new CliError("SYNTAX");
    }
    const steps = decodeInt(tokens[0], 1, 100000);
    if (steps > journal.remaining()) {
      throw new CliError("HISTORY");
    }
    for (let index = 0; index < steps; index += 1) {
      const entry = journal.pop();
      if (entry.kind === "register") {
        if (registry.contains(entry.ident)) {
          registry.remove(entry.ident);
        }
      } else {
        registry.restore(entry.project);
      }
    }
    return ["OK ROLLBACK steps=" + steps + " journal=" + journal.remaining() +
      " count=" + registry.count()];
  };
  engine.renderProject = function renderProject(project) {
    return "PROJECT id=" + project.ident + " status=" + deriveStatus(project) +
      " budget=" + project.budget + " deadline=" + project.deadline +
      " progress=" + project.progress + " spent=" + project.spent +
      " risk=" + riskScore(project);
  };
  return engine;
}

module.exports = { createOperationEngine };
