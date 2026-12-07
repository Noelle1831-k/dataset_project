#include "app.h"

int attr_mod(int value) {
    int biased = value - 10 + 1000;
    return biased / 2 - 500;
}

long long char_score(const Character *ch) {
    long long base = (long long)ch->level * 100;
    base += (long long)attr_mod(ch->strv) * 7;
    base += (long long)attr_mod(ch->dexv) * 5;
    base += (long long)attr_mod(ch->intv) * 6;
    base += (long long)attr_mod(ch->vitv) * 8;
    base += (long long)ch->eqcount * 15;
    return base;
}

long long char_power(const Character *ch) {
    long long total = (long long)ch->strv + ch->dexv + ch->intv + ch->vitv;
    return total * 2 + (long long)ch->level * 3
           + (long long)ch->eqcount * 11;
}

long long spent_points(const Character *ch) {
    return (long long)(ch->level - 1) * 3;
}

long long floor_div(long long num, long long den) {
    long long q = 0;
    long long r = 0;
    if (den == 0) {
        return 0;
    }
    q = num / den;
    r = num % den;
    if (r != 0 && ((r < 0) != (den < 0))) {
        q -= 1;
    }
    return q;
}

void cmd_stats(Store *store) {
    long long count = (long long)store->count;
    long long total_score = 0;
    long long total_power = 0;
    long long spent = 0;
    long long max_score = 0;
    long long min_score = 0;
    long long mean = 0;
    int first = 1;
    int i = 0;
    for (i = 0; i < store->count; i += 1) {
        const Character *ch = store->items[i];
        long long score = char_score(ch);
        total_score += score;
        total_power += char_power(ch);
        spent += spent_points(ch);
        if (first) {
            max_score = score;
            min_score = score;
            first = 0;
        } else {
            if (score > max_score) {
                max_score = score;
            }
            if (score < min_score) {
                min_score = score;
            }
        }
    }
    if (count == 0) {
        mean = 0;
        max_score = 0;
        min_score = 0;
    } else {
        mean = floor_div(total_score, count);
    }
    printf("STATS %lld %lld %lld %lld %lld %lld %lld\n", count, total_score,
           mean, max_score, min_score, total_power, spent);
}
