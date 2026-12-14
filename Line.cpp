#include "Line.h"

#include <iomanip>
#include <limits>
#include <sstream>
#include <utility>

using namespace std;

Line::Line() : start_(nullptr), end_(nullptr), center_(nullptr) {}

Line::Line(Point start, Point end, Point center) : Line() {
    start_ = new Point(start);
    end_ = new Point(end);
    center_ = new Point(center);
}

Line::Line(const Line& other)
    : Line(other.start(), other.end(), other.center()) {}

Line::Line(Line&& other) noexcept : Line() {
    *this = move(other);
}

Line::~Line() {
    delete start_;
    delete end_;
    delete center_;
}

Line& Line::operator=(const Line& other) {
    return *this = Line(other);
}

Line& Line::operator=(Line&& other) noexcept {
    swap(start_, other.start_);
    swap(end_, other.end_);
    swap(center_, other.center_);
    return *this;
}

Point Line::start() const {
    return start_ ? *start_ : Point{};
}

Point Line::end() const {
    return end_ ? *end_ : Point{};
}

Point Line::center() const {
    return center_ ? *center_ : Point{};
}

string Line::coordinates() const {
    const Point a = start();
    const Point b = end();
    const Point c = center();

    ostringstream text;
    text << "start (" << a[0] << ", " << a[1] << "), "
         << "end (" << b[0] << ", " << b[1] << "), "
         << "center (" << c[0] << ", " << c[1] << ')';
    return text.str();
}

string Line::ToString() const {
    return "Line: " + coordinates();
}

istream& operator>>(istream& input, Line& line) {
    Point start{}, end{}, center{};
    if (input >> start[0] >> start[1] >> end[0] >> end[1] >> center[0] >> center[1]) {
        line = Line(start, end, center);
    }
    return input;
}

ostream& operator<<(ostream& output, const Line& line) {
    const Point start = line.start();
    const Point end = line.end();
    const Point center = line.center();

    const auto precision = output.precision();
    output << setprecision(numeric_limits<double>::max_digits10)
           << start[0] << ' ' << start[1] << ' '
           << end[0] << ' ' << end[1] << ' '
           << center[0] << ' ' << center[1];
    output.precision(precision);
    return output;
}
