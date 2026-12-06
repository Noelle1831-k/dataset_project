#include "app.hpp"

#include <sstream>

using namespace std;

string scan_range(Store &store, const string &ident, int low, int high) {
    Image *image = store.get(ident);
    if (image == nullptr) {
        return "ERR NO_IMAGE";
    }
    if (low < 0 || low > 255 || high < 0 || high > 255 || low > high) {
        return "ERR RANGE";
    }
    ostringstream out;
    int count = 0;
    for (int y = 0; y < image->h; y += 1) {
        for (int x = 0; x < image->w; x += 1) {
            int value = image->pixels[y * image->w + x];
            if (value < low) {
                continue;
            }
            if (value > high) {
                continue;
            }
            out << "P " << x << " " << y << " " << value << "\n";
            count += 1;
        }
    }
    out << "END " << count;
    return out.str();
}
