#pragma once

#include <array>
#include <iosfwd>
#include <string>

using Point = std::array<double, 2>;

class Line {
    Point* start_ = nullptr;
    Point* end_ = nullptr;
    Point* center_ = nullptr;

protected:
    std::string coordinates() const;

public:
    Line() = default;
    Line(Point start, Point end, Point center);
    Line(const Line& other);
    Line(Line&& other) noexcept;
    virtual ~Line();
    Line& operator=(const Line& other);
    Line& operator=(Line&& other) noexcept;
    virtual std::string ToString() const;
    friend std::istream& operator>>(std::istream& input, Line& line);
    friend std::ostream& operator<<(std::ostream& output, const Line& line);
};
