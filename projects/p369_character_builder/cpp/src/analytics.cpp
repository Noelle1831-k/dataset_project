#include "app.hpp"

int attr_mod(int value) {
    int biased = value - 10 + 1000;
    return biased / 2 - 500;
}

long long char_score(const Character &ch) {
    long long base = (long long)ch.level * 100;
    base += (long long)attr_mod(ch.strv) * 7;
    base += (long long)attr_mod(ch.dexv) * 5;
    base += (long long)attr_mod(ch.intv) * 6;
    base += (long long)attr_mod(ch.vitv) * 8;
    base += (long long)ch.equipped.size() * 15;
    return base;
}

long long char_power(const Character &ch) {
    long long total = (long long)ch.strv + ch.dexv + ch.intv + ch.vitv;
    return total * 2 + (long long)ch.level * 3
           + (long long)ch.equipped.size() * 11;
}

long long spent_points(const Character &ch) {
    return (long long)(ch.level - 1) * 3;
}

long long floor_div(long long num, long long den) {
    if (den == 0) {
        return 0;
    }
    long long q = num / den;
    long long r = num % den;
    if (r != 0 && ((r < 0) != (den < 0))) {
        q -= 1;
    }
    return q;
}

void cmd_stats(Store &store, std::vector<std::string> &out) {
    long long count = (long long)store.items.size();
    long long total_score = 0;
    long long total_power = 0;
    long long spent = 0;
    long long max_score = 0;
    long long min_score = 0;
    bool first = true;
    for (size_t i = 0; i < store.items.size(); i += 1) {
        const Character &ch = store.items[i];
        long long score = char_score(ch);
        total_score += score;
        total_power += char_power(ch);
        spent += spent_points(ch);
        if (first) {
            max_score = score;
            min_score = score;
            first = false;
        } else {
            if (score > max_score) {
                max_score = score;
            }
            if (score < min_score) {
                min_score = score;
            }
        }
    }
    long long mean = 0;
    if (count == 0) {
        mean = 0;
        max_score = 0;
        min_score = 0;
    } else {
        mean = floor_div(total_score, count);
    }
    std::string row = "STATS " + std::to_string(count) + " "
                    + std::to_string(total_score) + " " + std::to_string(mean)
                    + " " + std::to_string(max_score) + " "
                    + std::to_string(min_score) + " "
                    + std::to_string(total_power) + " " + std::to_string(spent);
    out.push_back(row);
}
