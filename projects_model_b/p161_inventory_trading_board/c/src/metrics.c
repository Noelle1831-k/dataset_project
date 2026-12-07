#include "common.h"

void out_init(OutBuf *buf, char *storage, size_t cap) {
    if (buf == NULL || storage == NULL) {
        return;
    }
    buf->text = storage;
    buf->len = 0;
    buf->cap = cap;
    if (cap > 0) {
        storage[0] = '\0';
    }
}

void out_line(OutBuf *buf, const char *fmt, ...) {
    // Append one formatted line plus its newline, never overrunning the cap.
    if (buf == NULL || fmt == NULL || buf->text == NULL) {
        return;
    }
    if (buf->len + 2 >= buf->cap) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    int written = vsnprintf(buf->text + buf->len, buf->cap - buf->len, fmt, args);
    va_end(args);
    if (written < 0) {
        return;
    }
    size_t add = (size_t)written;
    if (buf->len + add + 1 >= buf->cap) {
        buf->len = buf->cap - 1;
        buf->text[buf->len] = '\0';
        return;
    }
    buf->len += add;
    buf->text[buf->len] = '\n';
    buf->len += 1;
    buf->text[buf->len] = '\0';
}

int64_t met_rating_bps(int64_t total, int count) {
    // Floor of the non-negative mean expressed in basis points.
    if (count <= 0) {
        return 0;
    }
    return total * 10000 / (int64_t)count;
}

void met_render_filter(OutBuf *buf, const SearchRow *rows, int count,
                       int64_t total) {
    out_line(buf, "OK FILTER count=%d total=%lld", count, (long long)total);
    for (int i = 0; i < count; i++) {
        const Listing *item = &rows[i].listing;
        out_line(buf, "ROW lid=%s item=%s seller=%s price=%lld qty=%lld rating=%lld",
                 item->id, item->item, item->seller,
                 (long long)item->price, (long long)item->qty,
                 (long long)rows[i].rating);
    }
}

void met_render_trade(OutBuf *buf, const char *lid, int64_t qty, int64_t cost,
                      int64_t fee, int64_t net, int64_t balance, int64_t left) {
    out_line(buf,
             "OK TRADE lid=%s qty=%lld cost=%lld fee=%lld net=%lld "
             "buyer_balance=%lld left=%lld",
             lid, (long long)qty, (long long)cost, (long long)fee,
             (long long)net, (long long)balance, (long long)left);
}

void met_render_remove(OutBuf *buf, const char *lid, int64_t qty) {
    out_line(buf, "OK REMOVE lid=%s qty=%lld", lid, (long long)qty);
}

void met_render_rate(OutBuf *buf, const char *pid, int64_t score, int count,
                     int64_t mean) {
    out_line(buf, "OK RATE pid=%s score=%lld count=%d mean_bps=%lld",
             pid, (long long)score, count, (long long)mean);
}
