"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

function parseFilters(tokens) {
  const criteria = {};
  for (const token of tokens) {
    const mark = token.indexOf("=");
    if (mark <= 0) {
      throw new lexer.LexError("SYNTAX");
    }
    const key = token.slice(0, mark);
    const value = token.slice(mark + 1);
    if (!domain.FILTER_KEYS.includes(key)) {
      throw new lexer.LexError("ARG");
    }
    if (Object.prototype.hasOwnProperty.call(criteria, key)) {
      throw new lexer.LexError("ARG");
    }
    if (value === "") {
      throw new lexer.LexError("ARG");
    }
    if (key === "suite") {
      if (!lexer.isName(value)) {
        throw new lexer.LexError("ARG");
      }
      criteria.suite = value;
    } else if (key === "status") {
      criteria.status = domain.decodeStatus(value);
    } else if (key === "priority") {
      criteria.priority = lexer.decodeInt(value, domain.PRIORITY_MIN, domain.PRIORITY_MAX);
    } else {
      criteria[key] = lexer.decodeInt(value, 0, domain.DURATION_MAX);
    }
  }
  return criteria;
}

function matches(item, criteria) {
  if (criteria.suite !== undefined && item.suite !== criteria.suite) {
    return false;
  }
  if (criteria.status !== undefined && item.status !== criteria.status) {
    return false;
  }
  if (criteria.priority !== undefined && item.priority !== criteria.priority) {
    return false;
  }
  if (criteria.min_duration !== undefined && item.durationMs < criteria.min_duration) {
    return false;
  }
  if (criteria.max_duration !== undefined && item.durationMs > criteria.max_duration) {
    return false;
  }
  return true;
}

function filterCases(registry, criteria) {
  return registry.allCases().filter((item) => matches(item, criteria)).sort((a, b) => (a.id < b.id ? -1 : a.id > b.id ? 1 : 0));
}

function runPlan(cases) {
  return cases.slice().sort((a, b) => {
    if (a.priority !== b.priority) {
      return a.priority - b.priority;
    }
    if (a.durationMs !== b.durationMs) {
      return a.durationMs - b.durationMs;
    }
    return a.id < b.id ? -1 : a.id > b.id ? 1 : 0;
  });
}

function suiteRanking(registry) {
  const rows = registry.suiteNames().map((name) => {
    const cases = registry.suiteCases(name);
    let total = 0;
    for (const item of cases) {
      total += domain.caseScore(item);
    }
    return { name, count: cases.length, score: Math.floor(total / Math.max(1, cases.length)) };
  });
  rows.sort((a, b) => {
    if (a.score !== b.score) {
      return b.score - a.score;
    }
    if (a.count !== b.count) {
      return b.count - a.count;
    }
    return a.name < b.name ? -1 : a.name > b.name ? 1 : 0;
  });
  return rows;
}

module.exports = { parseFilters, matches, filterCases, runPlan, suiteRanking };
