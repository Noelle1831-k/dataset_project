// Predicate filtering, range scans and deterministic multi-key ranking.
function createSearchIndex(journal) {
  function count(field, value) {
    let hits = 0;
    for (const entry of journal.entries()) {
      if (field === "kind" && entry.kind === value) {
        hits += 1;
      } else if (field === "team" && entry.team === value) {
        hits += 1;
      } else if (field === "mode" && entry.mode === value) {
        hits += 1;
      }
    }
    return hits;
  }

  function scanRange(low, high) {
    let hits = 0;
    for (const entry of journal.entries()) {
      if (entry.tick >= low && entry.tick <= high) {
        hits += 1;
      }
    }
    return hits;
  }

  function ranked(registry, limit) {
    if (limit <= 0) {
      return [];
    }
    const rows = [];
    for (const ident of registry.ids()) {
      const team = registry.lookup(ident);
      rows.push([-team.discipline, ident, team.goals]);
    }
    rows.sort((left, right) => {
      if (left[0] !== right[0]) {
        return left[0] - right[0];
      }
      return left[1] < right[1] ? -1 : left[1] > right[1] ? 1 : 0;
    });
    return rows.slice(0, limit);
  }

  function renderRanked(rows) {
    return rows.map((row) => `${row[1]}:${-row[0]}`).join(" ");
  }

  function matches(field, value, registry) {
    if (field === "team") {
      return registry.has(value);
    }
    if (field === "mode") {
      return ["LENIENT", "STANDARD", "STRICT"].includes(value);
    }
    if (field === "kind") {
      return ["FLAG", "STEP", "INIT", "UNDO"].includes(value);
    }
    return false;
  }

  return { count, scanRange, ranked, renderRanked, matches };
}

module.exports = { createSearchIndex };
