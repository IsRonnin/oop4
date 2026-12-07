#include "Line.h"

#include <istream>
#include <ostream>
#include <sstream>
#include <utility>

using std::istream;
using std::ostream;
using std::string;
using std::swap;

string Line::coordinates() const {
    const Point start = start_ ? *start_ : Point{};
    const Point end = end_ ? *end_ : Point{};
    const Point center = center_ ? *center_ : Point{};
    std::ostringstream text;
    text << "start (" << start[0] << ", " << start[1] << "), "
         << "end (" << end[0] << ", " << end[1] << "), "
         << "center (" << center[0] << ", " << center[1] << ')';
    return text.str();
}

Line::Line(Point start, Point end, Point center) : Line() {
    start_ = new Point(start);
    end_ = new Point(end);
    center_ = new Point(center);
}

Line::Line(const Line& other)
    : Line(other.start_ ? *other.start_ : Point{},
           other.end_ ? *other.end_ : Point{},
           other.center_ ? *other.center_ : Point{}) {}

Line::Line(Line&& other) noexcept : Line() {
    *this = std::move(other);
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
    return output << line.ToString();
}
