#include "app.hpp"

#include <algorithm>

std::vector<const Alien *> orderById(const std::vector<Alien> &aliens) {
    std::vector<const Alien *> ordered;
    for (std::size_t index = 0; index < aliens.size(); ++index) {
        ordered.push_back(&aliens[index]);
    }
    std::sort(ordered.begin(), ordered.end(),
              [](const Alien *left, const Alien *right) {
                  return left->ident < right->ident;
              });
    return ordered;
}

std::vector<const Alien *> rankTop(const std::vector<Alien> &aliens,
                                   int limit) {
    std::vector<const Alien *> ordered;
    for (std::size_t index = 0; index < aliens.size(); ++index) {
        ordered.push_back(&aliens[index]);
    }
    std::sort(ordered.begin(), ordered.end(),
              [](const Alien *left, const Alien *right) {
                  if (left->threat != right->threat) {
                      return left->threat > right->threat;
                  }
                  if (left->distance != right->distance) {
                      return left->distance < right->distance;
                  }
                  return left->ident < right->ident;
              });
    if (limit >= static_cast<int>(ordered.size())) {
        return ordered;
    }
    ordered.resize(static_cast<std::size_t>(limit));
    return ordered;
}

int threatBand(const Alien &alien) {
    if (alien.threat >= 80) {
        return 4;
    }
    if (alien.threat >= 50) {
        return 3;
    }
    if (alien.threat >= 25) {
        return 2;
    }
    return 1;
}

int highestThreat(const std::vector<Alien> &aliens) {
    int best = 0;
    for (std::size_t index = 0; index < aliens.size(); ++index) {
        if (aliens[index].threat > best) {
            best = aliens[index].threat;
        }
    }
    return best;
}
