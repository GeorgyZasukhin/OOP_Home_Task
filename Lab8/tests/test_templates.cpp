#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "Algorithms.h"
#include "conference_paper.h"
#include "journal_article.h"
#include "publication_archive.h"

#include <array>
#include <memory>
#include <sstream>
#include <string>
#include <utility>

namespace
{
    JournalArticle article(int year = 2025)
    {
        return JournalArticle{"10.1000/test", "Archives", "Bondar", year, 4,
                              SheetCount{125}, SheetCount{15}, {"Koval"}};
    }

    struct CopyOnly
    {
        explicit CopyOnly(int value) : value(value) {}
        CopyOnly(const CopyOnly&) = default;
        CopyOnly(CopyOnly&&) = delete;
        int value;
    };

    struct ThrowingCopy
    {
        inline static int live = 0;
        inline static int beforeThrow = -1;

        explicit ThrowingCopy(int value) : value(value) { ++live; }
        ThrowingCopy(const ThrowingCopy& other) : value(other.value)
        {
            if (beforeThrow == 0)
            {
                throw std::runtime_error("copy failed");
            }
            if (beforeThrow > 0)
            {
                --beforeThrow;
            }
            ++live;
        }

        ThrowingCopy(ThrowingCopy&& other) noexcept(false) : value(other.value)
        {
            other.value = -1;
            ++live;
        }

        ~ThrowingCopy() { --live; }

        int value;
    };
}

TEST_CASE("three_types")
{
    Catalog<int> issues;
    Catalog<std::string> authors;
    Catalog<JournalArticle> articles;
    CHECK(issues.empty());
    CHECK_THROWS_AS(issues.at(0), std::out_of_range);

    issues.add(4);
    issues.add(5);
    authors.add("Bondar");
    authors.add("Koval");
    articles.add(article());
    articles.add(article(2026));
    CHECK(issues.size() == 2);
    CHECK(authors.size() == 2);
    CHECK(articles.size() == 2);
    CHECK(authors.at(1) == "Koval");
    CHECK(articles.at(1).getYear() == 2026);
    CHECK_THROWS_AS(std::as_const(articles).at(2), std::out_of_range);
}

TEST_CASE("growth")
{
    Catalog<int> values;
    CHECK(values.capacity() == 0);
    const std::array<std::size_t, 9> expected{4, 4, 4, 4, 8, 8, 8, 8, 16};
    for (std::size_t i = 0; i < expected.size(); ++i)
    {
        values.add(static_cast<int>(i));
        CHECK(values.capacity() == expected[i]);
        CHECK(values.at(i) == static_cast<int>(i));
    }
}

TEST_CASE("copy")
{
    Catalog<std::string> source;
    source.add("Bondar");
    Catalog<std::string> copied(source);
    Catalog<std::string> assigned;
    assigned.add("Previous");
    assigned = source;

    source.at(0) = "Koval";
    CHECK(copied.at(0) == "Bondar");
    CHECK(assigned.at(0) == "Bondar");
    CHECK(&copied.at(0) != &source.at(0));
    CHECK(&assigned.at(0) != &source.at(0));

    const auto& same = assigned;
    assigned = same;
    CHECK(assigned.at(0) == "Bondar");
}

TEST_CASE("move")
{
    Catalog<std::unique_ptr<int>> source;
    source.add(std::make_unique<int>(7));
    const int* address = source.at(0).get();
    Catalog<std::unique_ptr<int>> moved(std::move(source));
    CHECK(source.empty());
    CHECK(source.capacity() == 0);
    CHECK(moved.at(0).get() == address);
    const auto& constant = moved;
    CHECK(*constant.at(0) == 7);

    Catalog<std::unique_ptr<int>> assigned;
    assigned.add(std::make_unique<int>(8));
    assigned = std::move(moved);
    CHECK(moved.empty());
    CHECK(moved.capacity() == 0);
    CHECK(*assigned.at(0) == 7);

    moved.add(std::make_unique<int>(9));
    CHECK(*moved.at(0) == 9);
    auto& same = assigned;
    assigned = std::move(same);
    CHECK(*assigned.at(0) == 7);
}

TEST_CASE("iteration")
{
    Catalog<int> values;
    std::sort(values.begin(), values.end());
    values.add(5);
    values.add(1);
    values.add(4);
    std::sort(values.begin(), values.end());
    std::vector<int> sorted;
    for (const int value : std::as_const(values))
    {
        sorted.push_back(value);
    }
    CHECK(sorted == std::vector<int>{1, 4, 5});
    CHECK(std::count_if(values.begin(), values.end(), [](int v) { return v > 1; })
          == 2);
}

TEST_CASE("predicates")
{
    Catalog<int> issues;
    issues.add(1);
    issues.add(4);
    const auto missing = catalog::findIf(issues, [](int v) { return v > 9; });
    CHECK(missing == issues.end());
    const auto found = catalog::findIf(issues, [](int v) { return v == 4; });
    REQUIRE(found != issues.end());
    CHECK(*found == 4);
    CHECK(catalog::countIf(issues, [](int v) { return v >= 1; }) == 2);
}

TEST_CASE("transform_reduce")
{
    Catalog<JournalArticle> articles;
    articles.add(article());
    articles.add(article(2026));
    const auto years = catalog::transformTo(articles,
        [](const JournalArticle& item) { return item.getYear(); });
    CHECK(years.at(0) == 2025);
    CHECK(years.at(1) == 2026);

    const auto sum = catalog::reduce(articles, SheetCount{},
        [](SheetCount total, const JournalArticle& item)
        {
            return total + item.getVolume();
        });
    CHECK(sum == SheetCount{280});
    CHECK(catalog::reduce(Catalog<int>{}, 14, std::plus<>{}) == 14);
}

TEST_CASE("specialization")
{
    Catalog<bool> flags;
    flags.add(true);
    flags.add(false);
    std::ostringstream out;
    catalog::printAll(flags, out);
    CHECK(out.str() == "так, ні\n");

    Catalog<int> values;
    values.add(1);
    values.add(0);
    std::ostringstream numbers;
    catalog::printAll(values, numbers);
    CHECK(numbers.str() == "1, 0\n");
}

TEST_CASE("text_output")
{
    Catalog<std::string> names;
    names.add("Bondar");
    names.add("Koval");
    std::ostringstream out;
    catalog::printAll(names, out);
    CHECK(out.str() == "Bondar\nKoval\n");
}

TEST_CASE("aliased_append")
{
    Catalog<std::string> items;
    for (const auto* value : {"First", "Second", "Third", "Fourth"})
    {
        items.add(value);
    }
    items.add(items.at(0));
    CHECK(items.at(0) == "First");
    CHECK(items.at(4) == "First");

    Catalog<std::unique_ptr<int>> pointers;
    for (int value = 1; value <= 4; ++value)
    {
        pointers.add(std::make_unique<int>(value));
    }
    pointers.add(std::move(pointers.at(0)));
    CHECK(pointers.at(0) == nullptr);
    CHECK(*pointers.at(4) == 1);
}

TEST_CASE("copy_only")
{
    Catalog<CopyOnly> values;
    for (int n = 1; n <= 5; ++n)
    {
        values.add(CopyOnly{n});
    }
    CHECK(values.at(4).value == 5);
    CHECK(values.capacity() == 8);
}

TEST_CASE("rollback")
{
    REQUIRE(ThrowingCopy::live == 0);
    ThrowingCopy::beforeThrow = -1;
    {
        Catalog<ThrowingCopy> source;
        for (int n = 1; n <= 4; ++n)
        {
            source.add(ThrowingCopy{n});
        }
        ThrowingCopy value{5};
        ThrowingCopy::beforeThrow = 2;
        CHECK_THROWS_AS(source.add(value), std::runtime_error);
        CHECK(ThrowingCopy::live == 5);
        CHECK(source.size() == 4);
        CHECK(source.capacity() == 4);
        CHECK(source.at(0).value == 1);
        CHECK(source.at(3).value == 4);

        ThrowingCopy::beforeThrow = -1;
        Catalog<ThrowingCopy> assigned;
        assigned.add(ThrowingCopy{9});
        ThrowingCopy::beforeThrow = 1;
        CHECK_THROWS_AS(assigned = source, std::runtime_error);
        CHECK(assigned.size() == 1);
        CHECK(assigned.at(0).value == 9);
        CHECK(ThrowingCopy::live == 6);

        ThrowingCopy::beforeThrow = -1;
        source.add(value);
        CHECK(source.size() == 5);
        source.clear();
        CHECK(source.size() == 0);
        CHECK(source.capacity() == 8);
        CHECK(ThrowingCopy::live == 2);
    }
    CHECK(ThrowingCopy::live == 0);
}

TEST_CASE("polymorphic_archive")
{
    PublicationArchive archive;
    archive.add(article().cloneOwned());
    archive.add(std::make_unique<ConferencePaper>(
        "10.1000/c", "Search", "Koval", 2025, "Kyiv", 28000, 2));
    CHECK(archive.size() == 2);
    CHECK(archive.totalVolume() == SheetCount{210});
    REQUIRE(archive.mostCoauthors() != nullptr);
    CHECK(archive.mostCoauthors()->getTitle() == "Archives");
    std::ostringstream out;
    archive.printCatalog(out);
    CHECK(out.str().find("Conference at Kyiv") != std::string::npos);
    archive.clear();
    CHECK(archive.size() == 0);
    CHECK(archive.mostCoauthors() == nullptr);
}
