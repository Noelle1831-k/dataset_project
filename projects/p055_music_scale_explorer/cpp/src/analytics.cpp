#include "app.hpp"

static void spanBounds(const std::vector<Scale> &scales, int &maxSpan,
                       int &minSpan) {
  if (scales.empty()) {
    maxSpan = -1;
    minSpan = -1;
    return;
  }
  maxSpan = scales[0].span();
  minSpan = scales[0].span();
  for (std::size_t i = 0; i < scales.size(); i += 1) {
    int width = scales[i].span();
    if (width > maxSpan) {
      maxSpan = width;
    }
    if (width < minSpan) {
      minSpan = width;
    }
  }
}

static long long sumNotes(const std::vector<Scale> &scales) {
  long long total = 0;
  for (std::size_t i = 0; i < scales.size(); i += 1) {
    for (std::size_t d = 0; d < scales[i].degrees.size(); d += 1) {
      total += scales[i].degrees[d];
    }
  }
  return total;
}

std::string formatStats(const Store &store) {
  const std::vector<Scale> &scales = store.slots;
  long long count = static_cast<long long>(scales.size());
  long long plays = 0;
  long long degSum = 0;
  long long spanSum = 0;
  for (std::size_t i = 0; i < scales.size(); i += 1) {
    plays += scales[i].plays;
    degSum += scales[i].degreeCount();
    spanSum += scales[i].span();
  }
  long long avgDeg = 0;
  long long avgSpan = 0;
  if (count > 0) {
    avgDeg = degSum / count;
    avgSpan = spanSum / count;
  }
  int maxSpan = 0;
  int minSpan = 0;
  spanBounds(scales, maxSpan, minSpan);
  if (count == 0) {
    maxSpan = 0;
    minSpan = 0;
  }
  std::string text = "STATS count=" + std::to_string(count) +
                     " plays=" + std::to_string(plays) +
                     " avgdeg=" + std::to_string(avgDeg) +
                     " avgspan=" + std::to_string(avgSpan) +
                     " maxspan=" + std::to_string(maxSpan) +
                     " minspan=" + std::to_string(minSpan) +
                     " sumnotes=" + std::to_string(sumNotes(scales));
  return text;
}
