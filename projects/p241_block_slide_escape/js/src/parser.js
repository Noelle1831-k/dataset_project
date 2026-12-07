"use strict";

const DIRS = { U: [-1, 0], D: [1, 0], L: [0, -1], R: [0, 1] };

function splitLine(line) {
  const text = line.trim();
  return text.length === 0 ? [] : text.split(/\s+/);
}

function toInt(text) {
  if (!/^[+-]?\d+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  return Number.isSafeInteger(value) ? value : null;
}

function boundedInt(text, low, high) {
  const value = toInt(text);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function parseId(text) {
  if (!text || text.length > 8) {
    return null;
  }
  return /^[A-Z0-9_]+$/.test(text) ? text : null;
}

function parseDir(text) {
  const key = text.toUpperCase();
  return DIRS[key] || null;
}

function routeBlock(parts) {
  if (parts.length < 3) {
    return null;
  }
  const action = parts[1].toUpperCase();
  if (action === "ADD" && parts.length === 7) {
    const bid = parseId(parts[2]);
    const nums = [3, 4, 5, 6].map((i) => boundedInt(parts[i], 0, 64));
    if (bid && nums.every((v) => v !== null)) {
      return { command: "BLOCK", args: ["ADD", bid].concat(nums) };
    }
  } else if (action === "DEL" && parts.length === 3) {
    const bid = parseId(parts[2]);
    if (bid) {
      return { command: "BLOCK", args: ["DEL", bid] };
    }
  } else if (action === "MOVE" && parts.length === 5) {
    const bid = parseId(parts[2]);
    const delta = parseDir(parts[3]);
    const steps = boundedInt(parts[4], 1, 9);
    if (bid && delta && steps !== null) {
      return { command: "BLOCK", args: ["MOVE", bid, parts[3].toUpperCase(), delta[0], delta[1], steps] };
    }
  }
  return null;
}

function routeState(parts) {
  if (parts.length === 1) {
    return { command: "STATE", args: ["ALL"] };
  }
  if (parts.length === 3 && parts[1].toUpperCase() === "BLOCK") {
    const bid = parseId(parts[2]);
    if (bid) {
      return { command: "STATE", args: ["BLOCK", bid] };
    }
  }
  if (parts.length === 4 && parts[1].toUpperCase() === "CELL") {
    const r = boundedInt(parts[2], 0, 64);
    const c = boundedInt(parts[3], 0, 64);
    if (r !== null && c !== null) {
      return { command: "STATE", args: ["CELL", r, c] };
    }
  }
  return null;
}

function route(parts) {
  if (parts.length === 0) {
    return null;
  }
  const name = parts[0].toUpperCase();
  if (name === "QUIT" && parts.length === 1) {
    return { command: "QUIT", args: [] };
  }
  if (name === "INIT" && parts.length === 2) {
    const level = boundedInt(parts[1], 1, 3);
    if (level !== null) {
      return { command: "INIT", args: [level] };
    }
  } else if (name === "BLOCK") {
    return routeBlock(parts);
  } else if (name === "MOVE" && parts.length === 2) {
    const delta = parseDir(parts[1]);
    if (delta) {
      return { command: "MOVE", args: [parts[1].toUpperCase(), delta[0], delta[1]] };
    }
  } else if (name === "UNDO" && parts.length === 2) {
    const count = boundedInt(parts[1], 1, 999);
    if (count !== null) {
      return { command: "UNDO", args: [count] };
    }
  } else if (name === "STATE") {
    return routeState(parts);
  } else if (name === "STATS" && parts.length === 1) {
    return { command: "STATS", args: [] };
  } else if (name === "RANK") {
    if (parts.length === 1) {
      return { command: "RANK", args: [5] };
    }
    if (parts.length === 2) {
      const top = boundedInt(parts[1], 1, 50);
      if (top !== null) {
        return { command: "RANK", args: [top] };
      }
    }
  }
  return null;
}

module.exports = { splitLine, toInt, parseId, parseDir, route };
