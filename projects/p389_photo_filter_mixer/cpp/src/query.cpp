#include "app.hpp"

int total_pixels(Store &st) {
    int total = 0;
    for (size_t i = 0; i < st.images.size(); i += 1) {
        total += st.images[i].n;
    }
    return total;
}

std::vector<std::string> cmd_list(Store &st) {
    std::vector<std::string> lines;
    lines.push_back("LIST images=" + std::to_string(st.images.size()) +
                    " filters=" + std::to_string(st.filters.size()) +
                    " pixels=" + std::to_string(total_pixels(st)));
    for (size_t i = 0; i < st.images.size(); i += 1) {
        const Image &img = st.images[i];
        lines.push_back("IMG " + img.id + " " + std::to_string(img.w) + " " +
                        std::to_string(img.h) + " " + history_summary(img));
    }
    for (size_t i = 0; i < st.filters.size(); i += 1) {
        const Filter &filt = st.filters[i];
        lines.push_back("FIL " + filt.id + " " + filt.op);
    }
    return lines;
}
