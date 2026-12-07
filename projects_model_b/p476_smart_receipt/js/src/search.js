"use strict";

const { checkFields, parseCategory, parseIntStrict, parseOrder, parseSort } = require("./lexer");

function filterReceipts(receipts, fields) {
  checkFields(fields, [], ["category", "min", "max", "sort", "order", "top"]);
  const category = fields.category === undefined ? undefined : parseCategory(fields.category);
  const minimum = fields.min === undefined ? 0 : parseIntStrict(fields.min, 0, 100000000);
  const maximum = fields.max === undefined ? 100000000 : parseIntStrict(fields.max, 0, 100000000);
  const sortKey = parseSort(fields.sort === undefined ? "id" : fields.sort);
  const order = parseOrder(fields.order === undefined ? "asc" : fields.order);
  const limit = fields.top === undefined ? undefined : parseIntStrict(fields.top, 0, 1000);

  let selected = receipts.filter((receipt) => {
    if (category !== undefined && receipt.category !== category) {
      return false;
    }
    return receipt.amount >= minimum && receipt.amount <= maximum;
  });

  const descending = order === "desc";
  if (sortKey === "id") {
    selected.sort((left, right) => {
      const result = left.id < right.id ? -1 : (left.id > right.id ? 1 : 0);
      return descending ? -result : result;
    });
  } else {
    selected.sort((left, right) => (left.id < right.id ? -1 : (left.id > right.id ? 1 : 0)));
    selected.sort((left, right) => {
      let result;
      if (left[sortKey] < right[sortKey]) {
        result = -1;
      } else if (left[sortKey] > right[sortKey]) {
        result = 1;
      } else {
        result = 0;
      }
      return descending ? -result : result;
    });
  }
  if (limit !== undefined) {
    selected = selected.slice(0, limit);
  }
  return selected;
}

module.exports = { filterReceipts };
