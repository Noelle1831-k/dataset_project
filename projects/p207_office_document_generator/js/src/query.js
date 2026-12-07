"use strict";

const store = require("./store");

function docsInOrder(state) {
  const result = [];
  for (let i = 0; i < state.order.length; i += 1) {
    const doc = state.docs[state.order[i]];
    if (doc !== undefined && doc !== null) {
      result.push(doc);
    }
  }
  return result;
}

function docsOfType(state, docType) {
  return docsInOrder(state).filter((doc) => doc.type === docType);
}

function allBlocks(state) {
  const result = [];
  const docs = docsInOrder(state);
  for (let i = 0; i < docs.length; i += 1) {
    for (let j = 0; j < docs[i].blocks.length; j += 1) {
      result.push({ doc: docs[i], block: docs[i].blocks[j] });
    }
  }
  return result;
}

function blockCosts(state) {
  return allBlocks(state).map((pair) => store.blockCost(pair.block.kind, pair.block.units));
}

function paginate(doc) {
  const capacity = store.pageCapacity(doc);
  const pages = [];
  let current = 0;
  for (let index = 0; index < doc.blocks.length; index += 1) {
    const block = doc.blocks[index];
    const cost = store.blockCost(block.kind, block.units);
    if (block.kind === "TEXT") {
      let left = cost;
      while (left > 0) {
        const space = capacity - current;
        if (space === 0) {
          pages.push(current);
          current = 0;
          continue;
        }
        const take = left > space ? space : left;
        current += take;
        left -= take;
        if (left > 0) {
          pages.push(current);
          current = 0;
        }
      }
    } else {
      if (current > 0 && cost > capacity - current) {
        pages.push(current);
        current = 0;
      }
      let left = cost;
      while (left > capacity) {
        pages.push(capacity);
        left -= capacity;
      }
      current += left;
    }
  }
  if (current > 0) {
    pages.push(current);
  }
  return pages;
}

function formatPage(doc) {
  const pages = paginate(doc);
  const used = store.docCost(doc);
  const fill = pages.length > 0 ? pages.join(",") : "-";
  return "PAGE " + doc.id + " pages=" + pages.length + " used=" + used + " fill=" + fill;
}

module.exports = { docsInOrder, docsOfType, allBlocks, blockCosts, paginate, formatPage };
