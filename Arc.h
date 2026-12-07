#pragma once

#include "Line.h"

class Arc : public Line {
    double* radius_ = nullptr;
    bool* clockwise_ = nullptr;

public:
    Arc() = default;
    Arc(Point start, Point end, Point center, double radius, bool clockwise);
    Arc(const Arc& other);
    Arc(Arc&& other) noexcept;
    ~Arc() override;
    Arc& operator=(const Arc& other);
    Arc& operator=(Arc&& other) noexcept;
    std::string ToString() const override;
    friend std::istream& operator>>(std::istream& input, Arc& arc);
    friend std::ostream& operator<<(std::ostream& output, const Arc& arc);
};
