#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "article_archive.h"

#include <algorithm>
#include <iomanip>
#include <limits>
#include <set>
#include <sstream>
#include <stdexcept>

namespace
{
    const Article first{"10.1000/a", "One", "Bondar", 2024, SheetCount{125}};
    const Article second{"10.1000/b", "Two", "Bondar", 2023, SheetCount{70}};
    const Article third{"10.1000/c", "One", "Koval", 2025, SheetCount{75}};
}

TEST_CASE("addition")
{
    SheetCount a{125};
    const SheetCount b{70};
    CHECK(a + b == b + a);
    CHECK(a == SheetCount{125});
    const SheetCount sum = a + b;
    CHECK(&(a += b) == &a);
    CHECK(a == sum);
    CHECK(a == SheetCount{195});
}

TEST_CASE("arithmetic")
{
    SheetCount a{125};
    CHECK(a - SheetCount{150} == SheetCount{-25});
    CHECK(a * 3 == SheetCount{375});
    CHECK(3 * a == a * 3);
    CHECK(-a == SheetCount{-125});
    CHECK(&(a -= SheetCount{25}) == &a);
    CHECK(&(a *= -2) == &a);
    CHECK(a == SheetCount{-200});
}

TEST_CASE("overflow")
{
    const SheetCount max{std::numeric_limits<std::int32_t>::max()};
    const SheetCount min{std::numeric_limits<std::int32_t>::min()};
    SheetCount value = max;
    CHECK_THROWS_AS(value += SheetCount{1}, std::overflow_error);
    CHECK(value == max);
    CHECK_THROWS_AS(min - SheetCount{1}, std::overflow_error);
    CHECK_THROWS_AS(-min, std::overflow_error);
    CHECK_THROWS_AS(max * 2, std::overflow_error);
}

TEST_CASE("comparisons")
{
    const SheetCount a{-5};
    const SheetCount b{0};
    CHECK(a == a);
    CHECK(a != b);
    CHECK(a < b);
    CHECK(b > a);
    CHECK(a <= a);
    CHECK(a <= b);
    CHECK(b >= a);
    CHECK_FALSE(a >= b);
}

TEST_CASE("equality")
{
    const Article revised{"10.1000/a", "One", "Bondar", 2025, SheetCount{99}};
    CHECK(first == first);
    CHECK(first == revised);
    CHECK(revised == first);
    CHECK(first != second);
    CHECK_FALSE(first.sameContent(revised));
    CHECK_FALSE(first < revised);
    CHECK_FALSE(revised < first);
}

TEST_CASE("ordering")
{
    const Article nextDoi{"10.1000/z", "One", "Bondar", 2024, SheetCount{1}};
    CHECK(first < nextDoi);
    CHECK(first < second);
    CHECK(second < third);
    CHECK(first < third);
    CHECK_FALSE(first < first);
    CHECK_FALSE(second < first);
}

TEST_CASE("sorting")
{
    std::vector<Article> articles{third, second, first, first};
    std::sort(articles.begin(), articles.end());
    CHECK(articles == std::vector<Article>{first, first, second, third});
    CHECK(std::set<Article>(articles.begin(), articles.end()).size() == 3);
}

TEST_CASE("formatting")
{
    std::ostringstream out;
    out << std::hex << std::setfill('_') << std::setprecision(1);
    const auto flags = out.flags();
    out << SheetCount{-5} << ' ' << first << ' ' << 42;
    CHECK(out.str() == "-0.05 \"10.1000/a\" \"One\" \"Bondar\" 2024 1.25 2a");
    CHECK(out.flags() == flags);
    CHECK(out.fill() == '_');
    CHECK(out.precision() == 1);
}

TEST_CASE("numeric_input")
{
    SheetCount value;
    std::istringstream in{"-21474836.48 0.05"};
    REQUIRE(static_cast<bool>(in >> value));
    CHECK(value.getHundredths() == std::numeric_limits<std::int32_t>::min());
    std::ostringstream out;
    out << value;
    CHECK(out.str() == "-21474836.48");
    REQUIRE(static_cast<bool>(in >> value));
    CHECK(value == SheetCount{5});
    for (const char* text : {"1.2", "2.00x", "21474836.48", ".50", "3.-5"})
    {
        std::istringstream bad{text};
        bad >> value;
        CHECK(bad.fail());
        CHECK(value == SheetCount{5});
    }
}

TEST_CASE("article_input")
{
    Article value;
    std::istringstream in{"\"10.1000/a\" \"One\" \"Bondar\" 2024 1.25"};
    REQUIRE(static_cast<bool>(in >> value));
    CHECK(value.sameContent(first));
    for (const char* text : {
             "\"10.1000/b\" \"Two\" \"Koval\" year 1.00",
             "\"10.1000/b\" \"Two\" \"Koval\" 2024 -1.00",
             "\"10.1000/b\" \"Two\" \"Koval\" 2024",
             "\"10.1000/b\" \"\" \"Koval\" 2024 1.00"})
    {
        std::istringstream bad{text};
        bad >> value;
        CHECK(bad.fail());
        CHECK(value.sameContent(first));
    }
}

TEST_CASE("round_trip")
{
    const Article escaped{"10.1000/quotes", "A \"quote\" and \\",
                          "Two Authors", 2026, SheetCount{305}};
    ArticleArchive original;
    original.add(first);
    original.add(escaped);
    std::stringstream file;
    REQUIRE(original.save(file));
    ArticleArchive loaded;
    REQUIRE(loaded.load(file));
    REQUIRE(loaded.getArticles().size() == 2);
    CHECK(loaded.getArticles()[0].sameContent(first));
    CHECK(loaded.getArticles()[1].sameContent(escaped));

    std::string text = file.str();
    text.pop_back();
    std::istringstream noNewline{text};
    REQUIRE(loaded.load(noNewline));
    CHECK(loaded.getArticles()[1].sameContent(escaped));
}

TEST_CASE("atomic_load")
{
    ArticleArchive archive;
    archive.add(second);
    std::stringstream file;
    file << first << "\n\"truncated";
    CHECK_FALSE(archive.load(file));
    CHECK(file.fail());
    REQUIRE(archive.getArticles().size() == 1);
    CHECK(archive.getArticles()[0].sameContent(second));

    std::istringstream empty;
    CHECK(archive.load(empty));
    CHECK(archive.getArticles().empty());
}
