const { parseTypeOrAll } = require("./parser");

function medianValue(amounts) {
  const count = amounts.length;
  if (count === 0) {
    return 0;
  }
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) {
    return amounts[middle];
  }
  return Math.floor((amounts[middle - 1] + amounts[middle]) / 2);
}

function statsDocuments(store, args) {
  if (args.length !== 1) {
    return "ERR SYNTAX";
  }
  const dtype = parseTypeOrAll(args[0]);
  if (dtype === null) {
    return "ERR ARG";
  }
  const amounts = [];
  let active = 0;
  let expired = 0;
  let total = 0;
  for (const doc of store.docs) {
    if (dtype !== "ALL" && doc.dtype !== dtype) {
      continue;
    }
    amounts.push(doc.amount);
    total += doc.amount;
    if (doc.status() === "ACTIVE") {
      active += 1;
    } else {
      expired += 1;
    }
  }
  const count = amounts.length;
  if (count === 0) {
    return "STATS 0 0 0 0 0 0 0 0";
  }
  amounts.sort((left, right) => left - right);
  const mean = Math.floor(total / count);
  const median = medianValue(amounts);
  const largest = amounts[count - 1];
  const smallest = amounts[0];
  return `STATS ${count} ${total} ${mean} ${median} ${active} ${expired} ${largest} ${smallest}`;
}

module.exports = { medianValue, statsDocuments };
