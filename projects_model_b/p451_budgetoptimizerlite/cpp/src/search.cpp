#include "common.hpp"

namespace engine {

namespace {

bool rankLess(const Envelope &left, const Envelope &right) {
  i64 leftUtil = utilBps(left);
  i64 rightUtil = utilBps(right);
  if (leftUtil != rightUtil) {
    return leftUtil > rightUtil;
  }
  return left.ident < right.ident;
}

}  // namespace

std::vector<Envelope> filterEnvelopes(const std::vector<Envelope> &envelopes,
                                      const std::string &mode, i64 minBps, i64 maxBps) {
  std::vector<Envelope> picked;
  for (const Envelope &env : envelopes) {
    if (!matchesMode(env, mode)) {
      continue;
    }
    i64 util = utilBps(env);
    if (util < minBps || util > maxBps) {
      continue;
    }
    picked.push_back(env);
  }
  std::sort(picked.begin(), picked.end(), rankLess);
  return picked;
}

std::vector<Envelope> topK(const std::vector<Envelope> &envelopes, std::size_t k) {
  std::vector<Envelope> ranked = envelopes;
  std::sort(ranked.begin(), ranked.end(), rankLess);
  if (k < ranked.size()) {
    ranked.resize(k);
  }
  return ranked;
}

std::size_t countOver(const std::vector<Envelope> &envelopes) {
  std::size_t total = 0;
  for (const Envelope &env : envelopes) {
    if (env.spent > env.limit) {
      total += 1;
    }
  }
  return total;
}

}  // namespace engine
