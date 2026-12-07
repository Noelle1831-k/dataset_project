"use strict";

function filterQuests(rows, roleMap, status = null, role = null, minDifficulty = null) {
  const selected = [];
  for (let i = 0; i < rows.length; i += 1) {
    const row = rows[i];
    if (status !== null && row.status !== status) {
      continue;
    }
    if (minDifficulty !== null && row.difficulty < minDifficulty) {
      continue;
    }
    if (role !== null) {
      let matched = false;
      for (let j = 0; j < row.team.length; j += 1) {
        if (roleMap[row.team[j]] === role) {
          matched = true;
          break;
        }
      }
      if (!matched) {
        continue;
      }
    }
    selected.push(row);
  }
  return selected;
}

function filterMembers(rows, role = null, minPoints = null) {
  const selected = [];
  for (let i = 0; i < rows.length; i += 1) {
    const row = rows[i];
    if (role !== null && row.role !== role) {
      continue;
    }
    if (minPoints !== null && row.points < minPoints) {
      continue;
    }
    selected.push(row);
  }
  return selected;
}

function compareId(left, right) {
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function sortQuests(rows, mode) {
  const copy = rows.slice();
  copy.sort((left, right) => {
    if (mode === "reward" && left.reward !== right.reward) {
      return right.reward - left.reward;
    }
    if (mode === "progress" && left.pct !== right.pct) {
      return right.pct - left.pct;
    }
    if (mode === "difficulty" && left.difficulty !== right.difficulty) {
      return right.difficulty - left.difficulty;
    }
    if (mode === "status" && left.rank !== right.rank) {
      return left.rank - right.rank;
    }
    return compareId(left, right);
  });
  return copy;
}

function sortMembers(rows, mode) {
  const copy = rows.slice();
  copy.sort((left, right) => {
    if (mode === "points" && left.points !== right.points) {
      return right.points - left.points;
    }
    if (mode === "completed" && left.completed !== right.completed) {
      return right.completed - left.completed;
    }
    if (mode === "active" && left.active !== right.active) {
      return right.active - left.active;
    }
    return compareId(left, right);
  });
  return copy;
}

function bounded(rows, limit) {
  if (limit === null || limit === undefined || limit >= rows.length) {
    return rows;
  }
  return rows.slice(0, limit);
}

module.exports = { filterQuests, filterMembers, sortQuests, sortMembers, bounded };
