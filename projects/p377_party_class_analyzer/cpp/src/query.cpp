#include "app.hpp"

std::vector<ClassItem *> select_by_role(const std::vector<ClassItem *> &items, const std::string &role) {
    std::vector<ClassItem *> selected;
    for (ClassItem *item : items) {
        if (item->role == role) {
            selected.push_back(item);
        }
    }
    return selected;
}

std::string format_class(const ClassItem &item) {
    char buffer[256];
    std::snprintf(buffer, sizeof(buffer), "CLASS %s %s %s %d %d %d %d %d",
                  item.cid.c_str(), item.name.c_str(), item.role.c_str(),
                  item.atk, item.dfn, item.util, item.cost, class_score(item));
    return std::string(buffer);
}

void query_role(Store &store, const std::string &role) {
    std::vector<ClassItem *> items = sorted_classes(store);
    std::vector<ClassItem *> selected = select_by_role(items, role);
    std::printf("QUERY role=%s count=%d\n", role.c_str(), static_cast<int>(selected.size()));
    for (ClassItem *item : selected) {
        std::string line = format_class(*item);
        std::printf("%s\n", line.c_str());
    }
}
