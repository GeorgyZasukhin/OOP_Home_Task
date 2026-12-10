#include "sheet_count.h"

#include <limits>
#include <stdexcept>

namespace
{
    std::int32_t checked(std::int64_t value)
    {
        if (value < std::numeric_limits<std::int32_t>::min()
            || value > std::numeric_limits<std::int32_t>::max())
        {
            throw std::overflow_error("Sheet count out of range");
        }
        return static_cast<std::int32_t>(value);
    }
}

SheetCount::SheetCount(std::int32_t hundredths)
    : hundredths_(hundredths)
{
}

std::int32_t SheetCount::getHundredths() const noexcept
{
    return hundredths_;
}

SheetCount& SheetCount::operator+=(SheetCount other)
{
    hundredths_ = checked(std::int64_t{hundredths_} + other.hundredths_);
    return *this;
}

SheetCount& SheetCount::operator-=(SheetCount other)
{
    hundredths_ = checked(std::int64_t{hundredths_} - other.hundredths_);
    return *this;
}

SheetCount& SheetCount::operator*=(int factor)
{
    static_assert(std::numeric_limits<int>::digits <= 31);
    hundredths_ = checked(std::int64_t{hundredths_} * factor);
    return *this;
}

SheetCount SheetCount::operator-() const
{
    return SheetCount{checked(-std::int64_t{hundredths_})};
}

SheetCount operator+(SheetCount first, SheetCount second)
{
    first += second;
    return first;
}

SheetCount operator-(SheetCount first, SheetCount second)
{
    first -= second;
    return first;
}

SheetCount operator*(SheetCount count, int factor)
{
    count *= factor;
    return count;
}

SheetCount operator*(int factor, SheetCount count)
{
    count *= factor;
    return count;
}

bool operator==(SheetCount first, SheetCount second) noexcept
{
    return first.getHundredths() == second.getHundredths();
}

bool operator!=(SheetCount first, SheetCount second) noexcept
{
    return !(first == second);
}

bool operator<(SheetCount first, SheetCount second) noexcept
{
    return first.getHundredths() < second.getHundredths();
}

bool operator>(SheetCount first, SheetCount second) noexcept
{
    return second < first;
}

bool operator<=(SheetCount first, SheetCount second) noexcept
{
    return !(second < first);
}

bool operator>=(SheetCount first, SheetCount second) noexcept
{
    return !(first < second);
}
