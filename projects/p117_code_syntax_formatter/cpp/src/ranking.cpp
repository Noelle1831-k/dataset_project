#include "app.hpp"

bool valid_key(const std::string &key) {
    return key == "id" || key == "lines" || key == "chars" || key == "issues";
}

long long metric(const Row &row, const std::string &key) {
    if (key == "lines") {
        return row.lines;
    }
    if (key == "chars") {
        return row.chars;
    }
    if (key == "issues") {
        return row.issues;
    }
    return 0;
}

static bool row_less(const Row &a, const Row &b, const std::string &key) {
    if (key == "id") {
        return a.buf->bid < b.buf->bid;
    }
    long long ma = metric(a, key);
    long long mb = metric(b, key);
    if (ma != mb) {
        return ma > mb;
    }
    return a.buf->bid < b.buf->bid;
}

void rank_rows(std::vector<Row> &rows, const std::string &key) {
    std::sort(rows.begin(), rows.end(),
              [&key](const Row &a, const Row &b) {
                  return row_less(a, b, key);
              });
}

void top_rows(std::vector<Row> &rows, const std::string &key, long long k) {
    rank_rows(rows, key);
    if (k >= (long long)rows.size()) {
        return;
    }
    rows.resize((size_t)k);
}
