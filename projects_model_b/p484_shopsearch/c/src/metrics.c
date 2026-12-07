#include "common.h"

void met_buf_init(TextBuf *buf) {
    buf->len = 0;
    buf->data[0] = '\0';
}

bool met_buf_line(TextBuf *buf, const char *format, ...) {
    if (buf->len >= OUT_CAP - 1) {
        return false;
    }
    va_list args;
    va_start(args, format);
    int written = vsnprintf(buf->data + buf->len, OUT_CAP - buf->len, format, args);
    va_end(args);
    if (written < 0) {
        return false;
    }
    size_t amount = (size_t)written;
    if (amount + 1 >= OUT_CAP - buf->len) {
        return false;
    }
    buf->len += amount;
    buf->data[buf->len++] = '\n';
    buf->data[buf->len] = '\0';
    return true;
}

static int met_cmp_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

static int64_t met_median(const int64_t *values, size_t count) {
    int64_t copy[REG_CAP];
    if (count == 0) {
        return 0;
    }
    memcpy(copy, values, count * sizeof(int64_t));
    qsort(copy, count, sizeof(int64_t), met_cmp_i64);
    size_t middle = count / 2;
    if (count % 2 == 1) {
        return copy[middle];
    }
    return (copy[middle - 1] + copy[middle]) / 2;
}

static int64_t met_percentile(const int64_t *values, size_t count, int64_t percent) {
    int64_t copy[REG_CAP];
    if (count == 0) {
        return 0;
    }
    memcpy(copy, values, count * sizeof(int64_t));
    qsort(copy, count, sizeof(int64_t), met_cmp_i64);
    int64_t rank = (percent * (int64_t)count + 99) / 100;
    int64_t index = rank - 1;
    if (index < 0) index = 0;
    if (index > (int64_t)count - 1) index = (int64_t)count - 1;
    return copy[index];
}

void met_report(const Product *products, size_t count, TextBuf *out) {
    int64_t prices[REG_CAP];
    int64_t ratings[REG_CAP];
    int64_t price_sum = 0;
    int64_t rating_sum = 0;
    int64_t total_value = 0;
    int64_t in_stock = 0;
    for (size_t index = 0; index < count; index++) {
        prices[index] = products[index].price;
        ratings[index] = products[index].rating;
        price_sum += products[index].price;
        rating_sum += products[index].rating;
        total_value += products[index].price * products[index].stock;
        if (products[index].stock > 0) {
            in_stock++;
        }
    }
    int64_t average_price = count == 0 ? 0 : price_sum / (int64_t)count;
    int64_t average_rating = count == 0 ? 0 : rating_sum / (int64_t)count;
    met_buf_line(out, "COUNT %" PRId64, (int64_t)count);
    met_buf_line(out, "IN_STOCK %" PRId64, in_stock);
    met_buf_line(out, "OUT_OF_STOCK %" PRId64, (int64_t)count - in_stock);
    met_buf_line(out, "AVG_PRICE %" PRId64, average_price);
    met_buf_line(out, "MEDIAN_PRICE %" PRId64, met_median(prices, count));
    met_buf_line(out, "P90_PRICE %" PRId64, met_percentile(prices, count, 90));
    met_buf_line(out, "AVG_RATING %" PRId64, average_rating);
    met_buf_line(out, "TOTAL_VALUE %" PRId64, total_value);
}
