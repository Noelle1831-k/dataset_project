#include "app.hpp"

static bool better(const std::vector<int> &lum, int left, int right) {
    if (lum[left] > lum[right]) {
        return true;
    }
    if (lum[left] == lum[right] && left < right) {
        return true;
    }
    return false;
}

int top_k(const Image &img, int k, std::vector<int> &idxs, std::vector<int> &lums) {
    lums.assign(img.n, 0);
    for (int i = 0; i < img.n; i += 1) {
        int base = i * 3;
        lums[i] = luma(img.px[base], img.px[base + 1], img.px[base + 2]);
    }
    idxs.clear();
    for (int idx = 0; idx < img.n; idx += 1) {
        if ((int)idxs.size() < k) {
            idxs.push_back(idx);
            int j = (int)idxs.size() - 1;
            while (j > 0) {
                int a = idxs[j - 1];
                int b = idxs[j];
                if (!better(lums, a, b)) {
                    break;
                }
                idxs[j - 1] = b;
                idxs[j] = a;
                j -= 1;
            }
            continue;
        }
        int last = idxs[idxs.size() - 1];
        if (!better(lums, idx, last)) {
            continue;
        }
        idxs[idxs.size() - 1] = idx;
        int j = k - 1;
        while (j > 0) {
            int a = idxs[j - 1];
            int b = idxs[j];
            if (!better(lums, a, b)) {
                break;
            }
            idxs[j - 1] = b;
            idxs[j] = a;
            j -= 1;
        }
    }
    return (int)idxs.size();
}

std::vector<std::string> render_top(const Image &img, int k) {
    std::vector<int> idxs;
    std::vector<int> lums;
    top_k(img, k, idxs, lums);
    std::vector<std::string> rows;
    rows.push_back("TOP " + img.id + " k=" + std::to_string(k));
    int rank = 1;
    for (size_t i = 0; i < idxs.size(); i += 1) {
        int idx = idxs[i];
        int base = idx * 3;
        rows.push_back("PIX " + std::to_string(rank) + " " + std::to_string(idx) + " " +
                       std::to_string(lums[idx]) + " " + std::to_string(img.px[base]) + " " +
                       std::to_string(img.px[base + 1]) + " " + std::to_string(img.px[base + 2]));
        rank += 1;
    }
    return rows;
}
