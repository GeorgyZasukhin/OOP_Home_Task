#pragma once

#include <cstdint>
#include <iosfwd>

class SheetCount
{
public:
    SheetCount() = default;
    explicit SheetCount(std::int32_t hundredths);

    std::int32_t getHundredths() const noexcept;

    SheetCount& operator+=(SheetCount other);
    SheetCount& operator-=(SheetCount other);
    SheetCount& operator*=(int factor);
    SheetCount operator-() const;

private:
    std::int32_t hundredths_ = 0;
};

SheetCount operator+(SheetCount first, SheetCount second);
SheetCount operator-(SheetCount first, SheetCount second);
SheetCount operator*(SheetCount count, int factor);
SheetCount operator*(int factor, SheetCount count);

bool operator==(SheetCount first, SheetCount second) noexcept;
bool operator!=(SheetCount first, SheetCount second) noexcept;
bool operator<(SheetCount first, SheetCount second) noexcept;
bool operator>(SheetCount first, SheetCount second) noexcept;
bool operator<=(SheetCount first, SheetCount second) noexcept;
bool operator>=(SheetCount first, SheetCount second) noexcept;

std::ostream& operator<<(std::ostream& out, SheetCount count);
std::istream& operator>>(std::istream& in, SheetCount& count);
