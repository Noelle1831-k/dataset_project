#include "app.hpp"

int class_score(const ClassItem &item) {
    return item.atk * 3 + item.dfn * 2 + item.util * 4 + role_bonus(item.role);
}

std::vector<ClassItem *> sorted_classes(Store &store) {
    std::vector<ClassItem *> items;
    for (std::size_t index = 0; index < store.classes.size(); index += 1) {
        items.push_back(&store.classes[index]);
    }
    std::sort(items.begin(), items.end(), [](ClassItem *left, ClassItem *right) {
        int left_score = class_score(*left);
        int right_score = class_score(*right);
        if (left_score != right_score) {
            return left_score > right_score;
        }
        return left->cid < right->cid;
    });
    return items;
}

void ranking_top(Store &store, int k) {
    std::vector<ClassItem *> items = sorted_classes(store);
    int limit = k;
    if (limit > static_cast<int>(items.size())) {
        limit = static_cast<int>(items.size());
    }
    std::printf("RANK k=%d count=%d\n", k, limit);
    int position = 1;
    for (int index = 0; index < limit; index += 1) {
        ClassItem *item = items[static_cast<std::size_t>(index)];
        std::printf("POS %d %s %d\n", position, item->cid.c_str(), class_score(*item));
        position += 1;
    }
}
