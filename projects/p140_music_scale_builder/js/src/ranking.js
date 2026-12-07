const { failure } = require("./parser");

const TOP_LIMIT = 50;

function compareScales(left, right) {
  if (left.count() !== right.count()) {
    return right.count() - left.count();
  }
  if (left.span() !== right.span()) {
    return right.span() - left.span();
  }
  if (left.root !== right.root) {
    return left.root - right.root;
  }
  if (left.id < right.id) {
    return -1;
  }
  return left.id > right.id ? 1 : 0;
}

function orderedScales(state) {
  const rows = state.scales.slice();
  rows.sort(compareScales);
  return rows;
}

function topScales(state, req) {
  if (!req.arity(2)) {
    return failure(req);
  }
  const limit = req.ranged(1, 1, TOP_LIMIT);
  if (req.error) {
    return failure(req);
  }
  const rows = orderedScales(state);
  const selected = Math.min(limit, rows.length);
  const lines = [];
  for (let position = 0; position < selected; position += 1) {
    const scale = rows[position];
    lines.push("RANK " + (position + 1) + " " + scale.id + " " + scale.count() + " " + scale.span());
  }
  lines.push("TOP " + selected);
  return lines.join("\n");
}

module.exports = { compareScales, orderedScales, topScales, TOP_LIMIT };
