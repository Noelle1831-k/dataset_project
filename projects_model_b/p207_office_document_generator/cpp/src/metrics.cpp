#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

size_t percentileIndex(size_t count, size_t percent) {
  size_t index = (count * percent + 99) / 100 - 1;
  if (index > count - 1) {
    index = count - 1;
  }
  return index;
}

i64 medianOf(const vector<i64> &sortedValues) {
  size_t count = sortedValues.size();
  if (count % 2 == 1) {
    return sortedValues[count / 2];
  }
  return (sortedValues[count / 2 - 1] + sortedValues[count / 2]) / 2;
}

}  // namespace

vector<string> engine::applyReport(const Registry &registry) {
  vector<Document> docs = registry.all();
  size_t count = docs.size();
  i64 totalWords = 0;
  i64 totalScore = 0;
  vector<i64> words;
  words.reserve(count);
  for (const Document &doc : docs) {
    totalWords += doc.words;
    totalScore += docScore(doc);
    words.push_back(doc.words);
  }
  i64 meanWords = count == 0 ? 0 : totalWords / static_cast<i64>(count);
  i64 meanScore = count == 0 ? 0 : totalScore / static_cast<i64>(count);
  i64 medianWords = 0;
  i64 p90Words = 0;
  i64 outliers = 0;
  if (count > 0) {
    sort(words.begin(), words.end());
    medianWords = medianOf(words);
    p90Words = words[percentileIndex(count, 90)];
    for (i64 value : words) {
      if (value > 2 * meanWords) {
        outliers += 1;
      }
    }
  }
  vector<string> lines;
  lines.push_back("OK report count=" + to_string(count));
  lines.push_back("STAT total_words=" + to_string(totalWords) +
                  " mean_words=" + to_string(meanWords) +
                  " median_words=" + to_string(medianWords) +
                  " p90_words=" + to_string(p90Words) +
                  " outliers=" + to_string(outliers) +
                  " total_score=" + to_string(totalScore) +
                  " mean_score=" + to_string(meanScore));
  return lines;
}

vector<string> engine::applyInspect(const Registry &registry,
                                    const vector<string> &args) {
  auto pairs = parsePairs(args, {"id"});
  if (pairs.count("id") == 0) {
    throw CliError{Status::Syntax};
  }
  string id = parseId(pairs.at("id"));
  const Document *doc = registry.find(id);
  if (doc == nullptr) {
    throw CliError{Status::NotFound};
  }
  return {
      "OK inspect id=" + doc->id + " kind=" + doc->kind + " style=" + doc->style +
      " words=" + to_string(doc->words) + " tables=" + to_string(doc->tables) +
      " images=" + to_string(doc->images) + " score=" + to_string(docScore(*doc)) +
      " created=" + to_string(doc->created) + " updated=" + to_string(doc->updated),
  };
}
