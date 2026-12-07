const { failure } = require("./parser");

function showScale(state, req) {
  if (!req.arity(2)) {
    return failure(req);
  }
  const id = req.ident(1);
  if (req.error) {
    return failure(req);
  }
  const scale = state.find(id);
  if (scale === null) {
    return "ERR NOENT";
  }
  const lines = ["SCALE " + scale.id + " " + scale.root + " " + scale.lo + " " + scale.hi + " " + scale.count()];
  let prev = 0;
  for (let index = 0; index < scale.count(); index += 1) {
    const semitone = scale.degrees[index];
    lines.push("DEG " + (index + 1) + " " + semitone + " " + (semitone - prev));
    prev = semitone;
  }
  let position = 0;
  for (let octave = scale.lo; octave <= scale.hi; octave += 1) {
    for (const semitone of scale.degrees) {
      position += 1;
      const midi = 12 * (octave + 1) + scale.root + semitone;
      lines.push("PITCH " + position + " " + midi);
    }
  }
  const span = scale.span();
  lines.push("SPAN " + span);
  lines.push("CENTS " + span * 100);
  return lines.join("\n");
}

function listScales(state, req) {
  if (!req.arity(2)) {
    return failure(req);
  }
  const token = req.tokens[1];
  let filterRoot = null;
  if (token !== "*") {
    filterRoot = req.ranged(1, 0, 11);
    if (req.error) {
      return failure(req);
    }
  }
  const rows = state.scales.slice().sort((left, right) => (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
  const lines = [];
  let matched = 0;
  for (const scale of rows) {
    if (filterRoot !== null && scale.root !== filterRoot) {
      continue;
    }
    matched += 1;
    lines.push("SCALE " + scale.id + " " + scale.root + " " + scale.lo + " " + scale.hi + " " + scale.count());
  }
  lines.push("COUNT " + matched);
  return lines.join("\n");
}

module.exports = { showScale, listScales };
