const ID_RE = /^[A-Za-z0-9_-]{1,32}$/;
const CATEGORIES = new Set(["strength", "cardio", "mobility"]);
const GOALS = new Set(["strength", "cardio", "weight", "flex"]);
const EQUIPMENT = new Set(["none", "home", "gym"]);

function splitLine(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function parseInteger(text) {
  if (!/^-?[0-9]+$/.test(text)) {
    return null;
  }
  return Number.parseInt(text, 10);
}

function validId(text) {
  return ID_RE.test(text);
}

function parseExercise(args) {
  if (args.length !== 7) {
    return [null, "SYNTAX"];
  }
  const [id, name, category, minutesText, intensityText, equipment, caloriesText] = args;
  if (!validId(id) || !ID_RE.test(name)) {
    return [null, "BAD_ID"];
  }
  if (!CATEGORIES.has(category)) {
    return [null, "BAD_CATEGORY"];
  }
  if (!EQUIPMENT.has(equipment)) {
    return [null, "BAD_EQUIPMENT"];
  }
  const minutes = parseInteger(minutesText);
  const intensity = parseInteger(intensityText);
  const calories = parseInteger(caloriesText);
  if (minutes === null || intensity === null || calories === null) {
    return [null, "BAD_RANGE"];
  }
  if (minutes < 1 || minutes > 240 || intensity < 1 || intensity > 5 || calories < 0 || calories > 5000) {
    return [null, "BAD_RANGE"];
  }
  return [{ id, name, category, minutes, intensity, equipment, calories }, null];
}

function parseProfile(args) {
  if (args.length !== 5) {
    return [null, "SYNTAX"];
  }
  const [id, levelText, goal, maxText, equipment] = args;
  if (!validId(id)) {
    return [null, "BAD_ID"];
  }
  if (!GOALS.has(goal)) {
    return [null, "BAD_CATEGORY"];
  }
  if (!EQUIPMENT.has(equipment)) {
    return [null, "BAD_EQUIPMENT"];
  }
  const level = parseInteger(levelText);
  const maxMinutes = parseInteger(maxText);
  if (level === null || maxMinutes === null) {
    return [null, "BAD_RANGE"];
  }
  if (level < 1 || level > 5 || maxMinutes < 5 || maxMinutes > 600) {
    return [null, "BAD_RANGE"];
  }
  return [{ id, level, goal, maxMinutes, equipment }, null];
}

function equipmentTier(name) {
  const tiers = { none: 0, home: 1, gym: 2 };
  return Object.prototype.hasOwnProperty.call(tiers, name) ? tiers[name] : -1;
}

function goalBonus(goal, category) {
  const table = {
    strength: { strength: 120, cardio: 20, mobility: 30 },
    cardio: { strength: 40, cardio: 120, mobility: 20 },
    weight: { strength: 75, cardio: 75, mobility: 20 },
    flex: { strength: 20, cardio: 30, mobility: 120 },
  };
  return table[goal][category] || 0;
}

module.exports = { CATEGORIES, splitLine, parseInteger, validId, parseExercise, parseProfile, equipmentTier, goalBonus };
