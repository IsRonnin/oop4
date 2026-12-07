#include "Arc.h"

#include <iostream>

using std::cin;
using std::cout;

int main() {
    Line line;
    Arc arc;
    cout << "Line: enter start, end and center coordinates (x y): ";
    if (!(cin >> line)) {
        return 1;
    }
    cout << "Arc: enter start, end, center, radius and direction (1 clockwise, 0 counterclockwise): ";
    if (!(cin >> arc)) {
        return 1;
    }
    cout << line << '\n' << arc << '\n';
}
