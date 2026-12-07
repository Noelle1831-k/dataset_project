// Stateful mutation engine and policy rules for the symbolic remover.

const { parseId, parseInteger, parseRange } = require("./lexer");
const {
  MAX_DIM,
  TRANSPARENT,
  ERR_SYNTAX,
  ERR_BAD_ARG,
  ERR_DUP_ID,
  ERR_NO_PHOTO,
  ERR_NO_HISTORY,
  ERR_BAD_MODE,
  validColor,
  modeOf,
  createPhoto,
} = require("./domain");
const { createJournal } = require("./journal");
const { subjectCount } = require("./metrics");

function createOperationEngine(registry) {
  const journals = new Map();

  function logFor(pid) {
    if (!journals.has(pid)) {
      journals.set(pid, createJournal());
    }
    return journals.get(pid);
  }

  function commit(photo) {
    photo.version += 1;
    logFor(photo.pid).push(photo);
  }

  function load(tokens) {
    if (tokens.length !== 5) {
      return [ERR_SYNTAX];
    }
    const pid = parseId(tokens[1]);
    const w = parseRange(tokens[2], 1, MAX_DIM);
    const h = parseRange(tokens[3], 1, MAX_DIM);
    const bg = parseRange(tokens[4], 0, 255);
    if (pid === null || w === null || h === null || bg === null) {
      return [ERR_BAD_ARG];
    }
    if (registry.find(pid) !== undefined) {
      return [ERR_DUP_ID];
    }
    const photo = createPhoto(pid, w, h, bg);
    registry.add(photo);
    logFor(pid).push(photo);
    return [`OK LOAD ${pid} w=${w} h=${h} pixels=${w * h} bg=${bg}`];
  }

  function paint(tokens) {
    if (tokens.length !== 5) {
      return [ERR_SYNTAX];
    }
    const pid = parseId(tokens[1]);
    const photo = registry.find(pid);
    if (photo === undefined) {
      return [pid === null ? ERR_BAD_ARG : ERR_NO_PHOTO];
    }
    const x = parseInteger(tokens[2]);
    const y = parseInteger(tokens[3]);
    const color = parseInteger(tokens[4]);
    if (x === null || y === null || color === null) {
      return [ERR_BAD_ARG];
    }
    if (!photo.inside(x, y) || !validColor(color)) {
      return [ERR_BAD_ARG];
    }
    photo.colors[photo.index(x, y)] = color;
    commit(photo);
    return [`OK PAINT ${pid} x=${x} y=${y} c=${color} version=${photo.version}`];
  }

  function mask(tokens) {
    if (tokens.length !== 5) {
      return [ERR_SYNTAX];
    }
    const pid = parseId(tokens[1]);
    const photo = registry.find(pid);
    if (photo === undefined) {
      return [pid === null ? ERR_BAD_ARG : ERR_NO_PHOTO];
    }
    const x = parseInteger(tokens[2]);
    const y = parseInteger(tokens[3]);
    const value = parseInteger(tokens[4]);
    if (x === null || y === null || value === null) {
      return [ERR_BAD_ARG];
    }
    if (!photo.inside(x, y) || (value !== 0 && value !== 1)) {
      return [ERR_BAD_ARG];
    }
    photo.masks[photo.index(x, y)] = value;
    commit(photo);
    return [`OK MASK ${pid} x=${x} y=${y} v=${value} ` +
      `subject=${subjectCount(photo)} version=${photo.version}`];
  }

  function cutout(photo) {
    let changed = 0;
    for (let i = 0; i < photo.colors.length; i += 1) {
      if (photo.masks[i] === 0 && photo.colors[i] !== TRANSPARENT) {
        photo.colors[i] = TRANSPARENT;
        changed += 1;
      }
    }
    return changed;
  }

  function replace(photo, color) {
    let changed = 0;
    for (let i = 0; i < photo.colors.length; i += 1) {
      if (photo.masks[i] === 0 && photo.colors[i] !== color) {
        photo.colors[i] = color;
        changed += 1;
      }
    }
    return changed;
  }

  function refine(photo, radius) {
    const oldMasks = photo.masks.slice();
    let changed = 0;
    for (let y = 0; y < photo.h; y += 1) {
      for (let x = 0; x < photo.w; x += 1) {
        if (oldMasks[y * photo.w + x] !== 1) {
          continue;
        }
        let fringe = false;
        for (let dy = -radius; dy <= radius && !fringe; dy += 1) {
          for (let dx = -radius; dx <= radius; dx += 1) {
            const nx = x + dx;
            const ny = y + dy;
            if (photo.inside(nx, ny) && oldMasks[ny * photo.w + nx] === 0) {
              fringe = true;
              break;
            }
          }
        }
        if (fringe) {
          photo.masks[y * photo.w + x] = 0;
          changed += 1;
        }
      }
    }
    return changed;
  }

  function apply(tokens) {
    if (tokens.length < 3 || tokens.length > 4) {
      return [ERR_SYNTAX];
    }
    const pid = parseId(tokens[1]);
    const photo = registry.find(pid);
    if (photo === undefined) {
      return [pid === null ? ERR_BAD_ARG : ERR_NO_PHOTO];
    }
    const mode = modeOf(tokens[2]);
    if (mode === null) {
      return [ERR_BAD_MODE];
    }
    const arg = tokens.length === 4 ? tokens[3] : null;
    let changed = 0;
    if (mode === "CUTOUT") {
      if (arg !== null) {
        return [ERR_BAD_ARG];
      }
      changed = cutout(photo);
    } else if (mode === "REFINE") {
      const radius = arg === null ? null : parseRange(arg, 1, 8);
      if (radius === null) {
        return [ERR_BAD_ARG];
      }
      changed = refine(photo, radius);
    } else {
      const color = arg === null ? null : parseRange(arg, 0, 255);
      if (color === null) {
        return [ERR_BAD_ARG];
      }
      changed = replace(photo, color);
    }
    commit(photo);
    const lines = [`OK APPLY ${pid} mode=${mode} changed=${changed} version=${photo.version}`];
    if (subjectCount(photo) === 0) {
      lines.push(`ALERT EMPTY_SUBJECT ${pid}`);
    }
    return lines;
  }

  function rollback(tokens) {
    if (tokens.length !== 3) {
      return [ERR_SYNTAX];
    }
    const pid = parseId(tokens[1]);
    const photo = registry.find(pid);
    if (photo === undefined) {
      return [pid === null ? ERR_BAD_ARG : ERR_NO_PHOTO];
    }
    const steps = parseInteger(tokens[2]);
    if (steps === null || steps < 1) {
      return [ERR_BAD_ARG];
    }
    if (!logFor(pid).rollback(photo, steps)) {
      return [ERR_NO_HISTORY];
    }
    return [`OK ROLLBACK ${pid} steps=${steps} version=${photo.version} ` +
      `subject=${subjectCount(photo)}`];
  }

  return { load, paint, mask, apply, rollback };
}

module.exports = { createOperationEngine };
