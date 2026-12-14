#include "Arc.h"

#include <iostream>

using namespace std;

int main() {
    Line line;
    Arc arc;

    cerr << "Line: x1 y1 x2 y2\n";
    if (!(cin >> line)) {
        cerr << "Invalid line\n";
        return 1;
    }

    cerr << "Arc: x1 y1 x2 y2 radius direction (1 clockwise, 0 counterclockwise)\n";
    if (!(cin >> arc)) {
        cerr << "Invalid arc\n";
        return 1;
    }

    cerr << line.ToString() << '\n' << arc.ToString() << '\n';
    cout << line << '\n' << arc << '\n';
}
