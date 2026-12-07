/* Predicate filtering, range scans and leaderboard ranking. */

const { ProtocolError, decodeInt, decodeName, requireKeys } = require("./lexer");
const domain = require("./domain");

function parseFilter(fields) {
  requireKeys(fields, [], ["patient", "symptom", "min_sev", "max_sev"]);
  const criteria = {
    patient: null,
    symptom: null,
    min_sev: domain.SEV_MIN,
    max_sev: domain.SEV_MAX,
  };
  if ("patient" in fields) {
    criteria.patient = decodeName(fields.patient);
  }
  if ("symptom" in fields) {
    criteria.symptom = decodeName(fields.symptom);
  }
  if ("min_sev" in fields) {
    criteria.min_sev = decodeInt(fields.min_sev, domain.SEV_MIN, domain.SEV_MAX);
  }
  if ("max_sev" in fields) {
    criteria.max_sev = decodeInt(fields.max_sev, domain.SEV_MIN, domain.SEV_MAX);
  }
  if (criteria.min_sev > criteria.max_sev) {
    throw new ProtocolError("BAD_ARG");
  }
  return criteria;
}

function matchEntry(entry, criteria) {
  if (criteria.patient !== null && entry.patient !== criteria.patient) {
    return false;
  }
  if (criteria.symptom !== null && entry.symptom !== criteria.symptom) {
    return false;
  }
  if (entry.severity < criteria.min_sev) {
    return false;
  }
  if (entry.severity > criteria.max_sev) {
    return false;
  }
  return true;
}

function filterEntries(registry, criteria) {
  const matched = [];
  for (const entry of registry.allEntries()) {
    if (matchEntry(entry, criteria)) {
      matched.push(entry);
    }
  }
  matched.sort((left, right) => {
    if (left.severity !== right.severity) {
      return right.severity - left.severity;
    }
    if (left.duration !== right.duration) {
      return right.duration - left.duration;
    }
    if (left.sid < right.sid) return -1;
    if (left.sid > right.sid) return 1;
    return 0;
  });
  return matched;
}

function renderFilter(entries) {
  const lines = [`FILTER ${entries.length}`];
  for (const entry of entries) {
    lines.push(domain.renderEntry(entry));
  }
  return lines;
}

function parseLeaderboard(fields) {
  requireKeys(fields, [], ["symptom", "k"]);
  let symptom = null;
  if ("symptom" in fields) {
    symptom = decodeName(fields.symptom);
  }
  let rank = domain.DEFAULT_RANK;
  if ("k" in fields) {
    rank = decodeInt(fields.k, 1, domain.MAX_RANK);
  }
  return { symptom, rank };
}

function leaderboard(registry, symptom, rank) {
  const totals = new Map();
  for (const entry of registry.allEntries()) {
    if (symptom !== null && entry.symptom !== symptom) {
      continue;
    }
    const slot = totals.get(entry.patient);
    if (slot === undefined) {
      totals.set(entry.patient, [entry.severity, 1]);
    } else {
      slot[0] += entry.severity;
      slot[1] += 1;
    }
  }
  const rows = [];
  for (const pair of totals.entries()) {
    rows.push([pair[0], Math.floor(pair[1][0] * 1000 / pair[1][1]), pair[1][1]]);
  }
  rows.sort((left, right) => {
    if (left[1] !== right[1]) return right[1] - left[1];
    if (left[2] !== right[2]) return right[2] - left[2];
    if (left[0] < right[0]) return -1;
    if (left[0] > right[0]) return 1;
    return 0;
  });
  return rows.slice(0, rank);
}

function renderLeaderboard(rows) {
  const lines = [`LEADERBOARD ${rows.length}`];
  for (let index = 0; index < rows.length; index += 1) {
    const row = rows[index];
    lines.push(`RANK ${index + 1} ${row[0]} ${row[1]} ${row[2]}`);
  }
  return lines;
}

module.exports = {
  parseFilter,
  matchEntry,
  filterEntries,
  renderFilter,
  parseLeaderboard,
  leaderboard,
  renderLeaderboard,
};
