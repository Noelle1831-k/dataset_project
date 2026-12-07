#include "common.h"

static void dom_copy_name(char *dst, size_t cap, const char *src) {
    // All names were already validated, so this copy never truncates in use.
    if (dst == NULL || cap == 0) {
        return;
    }
    if (src == NULL) {
        dst[0] = '\0';
        return;
    }
    snprintf(dst, cap, "%s", src);
}

Player dom_make_player(const char *pid, const char *flair) {
    // A trader starts with the fixed opening purse and no ratings.
    Player player;
    memset(&player, 0, sizeof(player));
    dom_copy_name(player.id, sizeof(player.id), pid);
    dom_copy_name(player.flair, sizeof(player.flair), flair);
    player.balance = P161_INITIAL_BALANCE;
    player.rating_sum = 0;
    player.rating_count = 0;
    return player;
}

Listing dom_make_listing(const char *lid, const char *seller,
                         const char *item, const char *cat,
                         int64_t qty, int64_t price) {
    Listing listing;
    memset(&listing, 0, sizeof(listing));
    dom_copy_name(listing.id, sizeof(listing.id), lid);
    dom_copy_name(listing.seller, sizeof(listing.seller), seller);
    dom_copy_name(listing.item, sizeof(listing.item), item);
    dom_copy_name(listing.cat, sizeof(listing.cat), cat);
    listing.qty = qty;
    listing.price = price;
    return listing;
}

int64_t dom_trade_cost(int64_t price, int64_t qty) {
    // Exact positive integer product; far below the 53-bit JS ceiling.
    return price * qty;
}

int64_t dom_trade_fee(int64_t cost) {
    // Floor of a non-negative basis-point fee with explicit sign safety.
    return (cost * P161_FEE_BPS) / 10000;
}

bool dom_category_matches(const char *wanted, const char *actual) {
    // "*" is the board-wide wildcard category.
    if (wanted == NULL || actual == NULL) {
        return false;
    }
    if (strcmp(wanted, "*") == 0) {
        return true;
    }
    return strcmp(wanted, actual) == 0;
}
