#pragma once

#include "Catalog.h"

#include <algorithm>
#include <functional>
#include <ostream>
#include <type_traits>
#include <utility>

namespace catalog
{
    template <typename Container, typename Predicate>
    auto findIf(const Container& items, Predicate predicate)
    {
        return std::find_if(items.begin(), items.end(), std::move(predicate));
    }

    template <typename Container, typename Predicate>
    std::size_t countIf(const Container& items, Predicate predicate)
    {
        return static_cast<std::size_t>(
            std::count_if(items.begin(), items.end(), std::move(predicate)));
    }

    template <typename T>
    void printValue(std::ostream& out, const T& value)
    {
        out << value;
    }

    // Для логічних позначок архіву використовуємо слова.
    template <>
    inline void printValue<bool>(std::ostream& out, const bool& value)
    {
        out << (value ? "так" : "ні");
    }

    template <typename Container>
    void printAll(const Container& items, std::ostream& out)
    {
        using Value = typename Container::value_type;
        auto current = items.begin();
        const auto end = items.end();

        if constexpr (std::is_arithmetic_v<Value>)
        {
            for (; current != end; ++current)
            {
                if (current != items.begin())
                {
                    out << ", ";
                }
                printValue<Value>(out, *current);
            }
            out << '\n';
        }
        else
        {
            for (; current != end; ++current)
            {
                printValue<Value>(out, *current);
                out << '\n';
            }
        }
    }

    template <typename Container, typename Transform>
    auto transformTo(const Container& items, Transform transform)
    {
        using Value = typename Container::value_type;
        using Result = std::decay_t<std::invoke_result_t<Transform&, const Value&>>;
        Catalog<Result> result;
        for (const auto& item : items)
        {
            result.add(std::invoke(transform, item));
        }
        return result;
    }

    template <typename Container, typename Value, typename Operation>
    Value reduce(const Container& items, Value initial, Operation operation)
    {
        for (const auto& item : items)
        {
            initial = std::invoke(operation, std::move(initial), item);
        }
        return initial;
    }
}
