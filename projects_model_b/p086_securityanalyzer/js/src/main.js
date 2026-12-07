"use strict";

const fs = require("fs");
const domain = require("./domain");
const { decodeInt, decodeWord, decodeUpper, parseLine, rangeCode } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { filterRows, leaderboard, rowTotals } = require("./search");
const { evaluateMetrics, formatAsset, formatFinding, formatStats } = require("./metrics");

const QUERY_KEYS = {
  FILTER: ["sev", "asset", "status", "cvss_min"],
  REPORT: ["asset"],
  LEADERBOARD: ["n"],
  ROLLBACK: ["n"],
};

function extraKeys(fields, allowed) {
  const keys = Object.keys(fields);
  for (let i = 0; i < keys.length; i += 1) {
    if (allowed.indexOf(keys[i]) < 0) {
      return true;
    }
  }
  return false;
}

function createCli() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);

  function cmdFilter(fields) {
    if (extraKeys(fields, QUERY_KEYS.FILTER)) {
      return { ok: false, code: "SYNTAX" };
    }
    const query = { sev: null, assetId: null, status: null, cvssMin: null };
    if (fields.sev !== undefined) {
      query.sev = decodeUpper(fields.sev, domain.SEV_ORDER);
      if (query.sev === null) {
        return { ok: false, code: "ARG" };
      }
    }
    if (fields.asset !== undefined) {
      query.assetId = decodeWord(fields.asset);
      if (query.assetId === null) {
        return { ok: false, code: "ARG" };
      }
      if (registry.find(query.assetId) === undefined) {
        return { ok: false, code: "NOT_FOUND" };
      }
    }
    if (fields.status !== undefined) {
      query.status = fields.status.toLowerCase();
      if (query.status !== domain.OPEN && query.status !== domain.CLOSED) {
        return { ok: false, code: "ARG" };
      }
    }
    if (fields.cvss_min !== undefined) {
      query.cvssMin = decodeInt(fields.cvss_min);
      if (query.cvssMin === null) {
        return { ok: false, code: "ARG" };
      }
      if (rangeCode(query.cvssMin, 0, 100) !== null) {
        return { ok: false, code: "RANGE" };
      }
    }
    const rows = filterRows(registry, query);
    if (rows.length === 0) {
      return { ok: true, lines: ["NONE"] };
    }
    const totals = rowTotals(rows);
    const lines = rows.map((row) => formatFinding(row));
    lines.push("FILTER count=" + rows.length + " open=" + totals.opened + " risk=" + totals.riskTotal);
    return { ok: true, lines };
  }

  function cmdReport(fields) {
    if (extraKeys(fields, QUERY_KEYS.REPORT)) {
      return { ok: false, code: "SYNTAX" };
    }
    if (fields.asset === undefined) {
      const lines = [];
      const ids = registry.assetIds();
      for (let i = 0; i < ids.length; i += 1) {
        lines.push(formatAsset(registry.find(ids[i])));
      }
      lines.push("SUMMARY assets=" + registry.countAssets() +
        " findings=" + registry.countFindings() +
        " open=" + registry.countOpen() +
        " total_risk=" + registry.totalRisk());
      return { ok: true, lines };
    }
    const assetId = decodeWord(fields.asset);
    const asset = registry.find(assetId);
    if (asset === undefined) {
      return { ok: false, code: "NOT_FOUND" };
    }
    const lines = [formatAsset(asset)];
    const cves = Object.keys(asset.findings).sort();
    for (let i = 0; i < cves.length; i += 1) {
      lines.push(formatFinding(asset.findings[cves[i]]));
    }
    const totals = rowTotals(domain.openRows(asset));
    lines.push("SUMMARY findings=" + cves.length + " open=" + totals.opened + " risk=" + totals.riskTotal);
    return { ok: true, lines };
  }

  function cmdLeaderboard(fields) {
    if (extraKeys(fields, QUERY_KEYS.LEADERBOARD)) {
      return { ok: false, code: "SYNTAX" };
    }
    let limit = 5;
    if (fields.n !== undefined) {
      limit = decodeInt(fields.n);
      if (limit === null) {
        return { ok: false, code: "ARG" };
      }
      if (rangeCode(limit, 1, 100) !== null) {
        return { ok: false, code: "RANGE" };
      }
    }
    const ranked = leaderboard(registry, limit);
    const lines = [];
    for (let i = 0; i < ranked.length; i += 1) {
      const entry = ranked[i];
      lines.push("RANK pos=" + (i + 1) + " id=" + entry.asset.assetId + " host=" + entry.asset.host +
        " risk=" + entry.risk + " open=" + entry.open + " posture=" + domain.posture(entry.asset));
    }
    lines.push(formatStats(evaluateMetrics(ranked.map((entry) => entry.risk))));
    return { ok: true, lines };
  }

  function cmdRollback(fields) {
    if (extraKeys(fields, QUERY_KEYS.ROLLBACK)) {
      return { ok: false, code: "SYNTAX" };
    }
    let count = 1;
    if (fields.n !== undefined) {
      count = decodeInt(fields.n);
      if (count === null) {
        return { ok: false, code: "ARG" };
      }
      if (rangeCode(count, 1, 1000) !== null) {
        return { ok: false, code: "RANGE" };
      }
    }
    const available = journal.size();
    if (available === 0) {
      return { ok: false, code: "EMPTY" };
    }
    if (count > available) {
      return { ok: false, code: "RANGE" };
    }
    const done = journal.rollback(registry, count);
    return { ok: true, lines: ["ROLLBACK undone=" + done + " remaining=" + journal.size()] };
  }

  const routes = {
    FILTER: cmdFilter,
    REPORT: cmdReport,
    LEADERBOARD: cmdLeaderboard,
    ROLLBACK: cmdRollback,
  };

  function handleLine(text) {
    const parsed = parseLine(text);
    if (!parsed.ok) {
      return { ok: false, code: parsed.code };
    }
    if (parsed.command === "EXIT" || parsed.command === "QUIT") {
      if (Object.keys(parsed.fields).length > 0) {
        return { ok: false, code: "SYNTAX" };
      }
      return { ok: true, lines: [], stop: true };
    }
    const handled = engine.handle(parsed.command, parsed.fields);
    if (handled !== null) {
      return { ok: handled.ok, code: handled.code, lines: handled.lines || [], stop: false };
    }
    const route = routes[parsed.command];
    if (route === undefined) {
      return { ok: false, code: "SYNTAX" };
    }
    const result = route(parsed.fields);
    return { ok: result.ok, code: result.code, lines: result.lines || [], stop: false };
  }

  return { registry, journal, engine, handleLine };
}

function runCli(text) {
  const cli = createCli();
  const rows = text.split("\n");
  const out = [];
  for (let i = 0; i < rows.length; i += 1) {
    const line = rows[i].trim();
    if (!line) {
      continue;
    }
    const result = cli.handleLine(line);
    if (result.ok) {
      for (let j = 0; j < result.lines.length; j += 1) {
        out.push(result.lines[j]);
      }
    } else {
      out.push("ERR " + result.code);
    }
    if (result.stop) {
      break;
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

if (require.main === module) {
  runCli(fs.readFileSync(0, "utf8"));
}

module.exports = { createCli, runCli };
