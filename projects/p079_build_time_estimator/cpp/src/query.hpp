#ifndef BUILD_ESTIMATOR_QUERY_HPP
#define BUILD_ESTIMATOR_QUERY_HPP

#include "app.hpp"

std::vector<std::pair<std::string, ll> > elapsed_rows(const Store &store);
std::vector<std::pair<std::string, ll> > filter_by_limit(const Store &store, ll max_total);

#endif
