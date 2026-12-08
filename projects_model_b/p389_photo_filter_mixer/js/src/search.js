"use strict";

const { formatFilterLine, renderSearchHeader } = require("./metrics");

function matches(preset, category, minimumBp) {
  const categoryOk = category === "ALL" || preset.category === category;
  return categoryOk && preset.strengthBp >= minimumBp;
}

function rankKey(left, right) {
  if (right.strengthBp !== left.strengthBp) {
    return right.strengthBp - left.strengthBp;
  }
  if (left.filterId < right.filterId) {
    return -1;
  }
  if (left.filterId > right.filterId) {
    return 1;
  }
  return 0;
}

function searchPresets(registry, category, minimumBp) {
  const selected = registry.filterValues()
    .filter((preset) => matches(preset, category, minimumBp));
  selected.sort(rankKey);
  const strengths = selected.map((preset) => preset.strengthBp);
  const lines = [renderSearchHeader(selected.length, strengths)];
  if (selected.length === 0) {
    lines.push("EMPTY");
    return lines;
  }
  selected.forEach((preset) => {
    lines.push(formatFilterLine(preset, registry.usage(preset.filterId)));
  });
  return lines;
}

module.exports = { matches, rankKey, searchPresets };
