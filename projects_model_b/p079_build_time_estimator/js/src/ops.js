"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");

function createOperationEngine(registry, journal) {
  function describe(project) {
    const total = domain.estimate(project).total;
    return `total=${total} status=${domain.statusFor(total)}`;
  }

  function register(tokens) {
    if (tokens.length < 1) {
      return { lines: null, error: "BAD_SYNTAX" };
    }
    const identity = lexer.decodeId(tokens[0]);
    if (identity.error !== null) {
      return { lines: null, error: identity.error };
    }
    const decoded = lexer.decodeAssignments(tokens.slice(1));
    if (decoded.error !== null) {
      return { lines: null, error: decoded.error };
    }
    if (Object.keys(decoded.fields).length === 0) {
      return { lines: null, error: "MISSING_FIELD" };
    }
    const fieldError = lexer.validateBuildFields(decoded.fields, true);
    if (fieldError !== null) {
      return { lines: null, error: fieldError };
    }
    const project = domain.createProject(identity.value, decoded.fields);
    if (domain.checkInvariants(project) !== null) {
      return { lines: null, error: "BAD_VALUE" };
    }
    if (registry.get(identity.value) !== undefined) {
      return { lines: null, error: "EXISTS" };
    }
    journal.record("REGISTER", identity.value, registry.snapshot());
    registry.add(project);
    return {
      lines: [`OK REGISTER id=${identity.value} ${describe(project)}`],
      error: null,
    };
  }

  function update(tokens) {
    if (tokens.length < 1) {
      return { lines: null, error: "BAD_SYNTAX" };
    }
    const identity = lexer.decodeId(tokens[0]);
    if (identity.error !== null) {
      return { lines: null, error: identity.error };
    }
    const decoded = lexer.decodeAssignments(tokens.slice(1));
    if (decoded.error !== null) {
      return { lines: null, error: decoded.error };
    }
    if (Object.keys(decoded.fields).length === 0) {
      return { lines: null, error: "MISSING_FIELD" };
    }
    const fieldError = lexer.validateBuildFields(decoded.fields, false);
    if (fieldError !== null) {
      return { lines: null, error: fieldError };
    }
    const project = registry.get(identity.value);
    if (project === undefined) {
      return { lines: null, error: "NOT_FOUND" };
    }
    const changed = domain.changeProject(project, decoded.fields);
    if (domain.checkInvariants(changed) !== null) {
      return { lines: null, error: "BAD_VALUE" };
    }
    journal.record("UPDATE", identity.value, registry.snapshot());
    registry.put(changed);
    return {
      lines: [`OK UPDATE id=${identity.value} ${describe(changed)}`],
      error: null,
    };
  }

  function remove(tokens) {
    if (tokens.length !== 1) {
      return { lines: null, error: "BAD_SYNTAX" };
    }
    const identity = lexer.decodeId(tokens[0]);
    if (identity.error !== null) {
      return { lines: null, error: identity.error };
    }
    if (registry.get(identity.value) === undefined) {
      return { lines: null, error: "NOT_FOUND" };
    }
    journal.record("REMOVE", identity.value, registry.snapshot());
    registry.remove(identity.value);
    return {
      lines: [`OK REMOVE id=${identity.value} count=${registry.count()}`],
      error: null,
    };
  }

  function rollback(tokens) {
    if (tokens.length > 1) {
      return { lines: null, error: "BAD_SYNTAX" };
    }
    let steps = 1;
    if (tokens.length === 1) {
      const decoded = lexer.decodeUint(tokens[0]);
      if (decoded.error !== null) {
        return { lines: null, error: decoded.error };
      }
      steps = decoded.value;
    }
    if (steps === 0) {
      return { lines: null, error: "BAD_ARG" };
    }
    if (journal.depth() === 0) {
      return { lines: null, error: "NO_HISTORY" };
    }
    const reverted = journal.revert(steps);
    if (reverted.error !== null) {
      return { lines: null, error: reverted.error };
    }
    registry.restore(reverted.state);
    return {
      lines: [`OK ROLLBACK reverted=${steps} count=${registry.count()}`],
      error: null,
    };
  }

  function filter(tokens) {
    const decoded = lexer.decodeAssignments(tokens);
    if (decoded.error !== null) {
      return { lines: null, error: decoded.error };
    }
    const fieldError = lexer.validateFilterFields(decoded.fields);
    if (fieldError !== null) {
      return { lines: null, error: fieldError };
    }
    return { lines: search.filterProjects(registry.allProjects(), decoded.fields), error: null };
  }

  function leaderboard(tokens) {
    if (tokens.length > 1) {
      return { lines: null, error: "BAD_SYNTAX" };
    }
    let limit = 5;
    if (tokens.length === 1) {
      const decoded = lexer.decodeUint(tokens[0]);
      if (decoded.error !== null) {
        return { lines: null, error: decoded.error };
      }
      limit = decoded.value;
      if (limit === 0 || limit > 1000) {
        return { lines: null, error: "BAD_VALUE" };
      }
    }
    return { lines: search.leaderboard(registry.allProjects(), limit), error: null };
  }

  function report(tokens) {
    if (tokens.length !== 0) {
      return { lines: null, error: "BAD_SYNTAX" };
    }
    return { lines: metrics.reportLines(registry.allProjects()), error: null };
  }

  return { register, update, remove, rollback, filter, leaderboard, report };
}

module.exports = { createOperationEngine };
