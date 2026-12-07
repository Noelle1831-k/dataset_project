"use strict";

function countOccurrences(haystack, needle) {
  let count = 0;
  let pos = 0;
  const step = needle.length;
  while (step > 0) {
    const found = haystack.indexOf(needle, pos);
    if (found < 0) {
      break;
    }
    count += 1;
    pos = found + step;
  }
  return count;
}

function bookRelevance(book, needle) {
  const titleHits = countOccurrences(book.title.toLowerCase(), needle);
  const authorHits = countOccurrences(book.author.toLowerCase(), needle);
  const summaryHits = countOccurrences(book.summary.toLowerCase(), needle);
  return titleHits * 5 + authorHits * 3 + summaryHits * 2;
}

function sortSearch(matches) {
  return matches.sort((left, right) => {
    if (left.relevance !== right.relevance) {
      return right.relevance - left.relevance;
    }
    if (left.book.score !== right.book.score) {
      return right.book.score - left.book.score;
    }
    return left.book.id - right.book.id;
  });
}

function sortList(books) {
  return books.sort((left, right) => {
    if (left.year !== right.year) {
      return left.year - right.year;
    }
    return left.id - right.id;
  });
}

module.exports = { countOccurrences, bookRelevance, sortSearch, sortList };
