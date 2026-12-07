#include "app.hpp"

long long elementArea(const Item &item) {
    return item.w * item.h;
}

std::vector<RankRow> rankSummary(const std::vector<Item> &items, long long limit) {
    std::vector<RankRow> result;
    if (limit <= 0) {
        return result;
    }
    std::vector<Item> ordered = items;
    std::sort(ordered.begin(), ordered.end(), [](const Item &first, const Item &second) {
        long long first_area = first.w * first.h;
        long long second_area = second.w * second.h;
        if (first_area != second_area) {
            return first_area > second_area;
        }
        if (first.y != second.y) {
            return first.y < second.y;
        }
        if (first.x != second.x) {
            return first.x < second.x;
        }
        return first.id < second.id;
    });
    long long available = static_cast<long long>(ordered.size());
    if (limit > available) {
        limit = available;
    }
    for (long long index = 0; index < limit; index += 1) {
        RankRow row;
        row.rank = index + 1;
        row.id = ordered[static_cast<std::size_t>(index)].id;
        row.area = elementArea(ordered[static_cast<std::size_t>(index)]);
        result.push_back(row);
    }
    return result;
}
