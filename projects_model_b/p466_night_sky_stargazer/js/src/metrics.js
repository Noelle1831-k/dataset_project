"use strict";

const { KINDS } = require("./domain");

function formatObject(object) {
  return `OBJ ${object.id} ${object.kind} ${object.magnitude} ${object.ra} ${object.dec} ${object.constellation}`;
}

function calculate(registry) {
  const rows = registry.list();
  const magnitudes = rows.map((object) => object.magnitude).sort((a, b) => a - b);
  const count = magnitudes.length;
  let total = 0;
  for (const magnitude of magnitudes) total += magnitude;
  const mean = count === 0 ? 0 : Math.floor(total / count);
  let median = 0;
  if (count > 0) {
    const middle = Math.floor(count / 2);
    median = count % 2 === 1
      ? magnitudes[middle]
      : Math.floor((magnitudes[middle - 1] + magnitudes[middle]) / 2);
  }
  let north = 0;
  for (const object of rows) {
    if (object.dec > 0) north += 1;
  }
  return { count, kinds: registry.kindCounts(), mean, median, north };
}

function reportLine(registry) {
  const result = calculate(registry);
  const parts = KINDS.map((kind) => `${kind.toLowerCase()}=${result.kinds[kind]}`);
  return `REPORT count=${result.count} ${parts.join(" ")} mean_mag=${result.mean} median_mag=${result.median} north=${result.north}`;
}

module.exports = { formatObject, calculate, reportLine };
