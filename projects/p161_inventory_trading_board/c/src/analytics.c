#include "app.h"

static int price_compare(const void *left, const void *right) {
    ll a = *(const ll *)left;
    ll b = *(const ll *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void cmd_stats(Board *board, char tokens[][MAX_TOKEN_LEN], int argc,
               char *out, size_t cap) {
    if (argc != 1) {
        output_set(out, cap, "ERR ARG");
        return;
    }
    const Listing *active[MAX_LISTINGS];
    ll prices[MAX_LISTINGS];
    int count = 0;
    ll total_qty = 0;
    ll total_value = 0;
    int i = 0;
    while (i < board->state.listing_count) {
        const Listing *listing = &board->state.listings[i];
        if (listing_active(listing)) {
            active[count] = listing;
            prices[count] = listing->price;
            total_qty += listing->qty;
            total_value += listing->price * listing->qty;
            count++;
        }
        i++;
    }
    qsort(prices, (size_t)count, sizeof(ll), price_compare);
    ll avg_price = 0;
    if (count > 0) {
        ll sum = 0;
        int j = 0;
        while (j < count) {
            sum += prices[j];
            j++;
        }
        avg_price = sum / count;
    }
    ll median_price = 0;
    if (count > 0) {
        median_price = prices[(count - 1) / 2];
    }
    int sellers = 0;
    int k = 0;
    while (k < count) {
        int prior = 0;
        bool seen = false;
        while (prior < k) {
            if (strcmp(active[prior]->owner, active[k]->owner) == 0) {
                seen = true;
                break;
            }
            prior++;
        }
        if (!seen) {
            sellers++;
        }
        k++;
    }
    snprintf(out, cap,
             "STATS listings=%d qty=%lld value=%lld avg_price=%lld "
             "median_price=%lld sellers=%d trades=%lld volume=%lld "
             "players=%d",
             count, total_qty, total_value, avg_price, median_price,
             sellers, board->state.trade_count, board->state.volume,
             board->state.player_count);
}
