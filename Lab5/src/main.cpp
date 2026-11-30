#include "article_archive.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <numeric>
#include <set>
#include <sstream>

int main()
{
    const SheetCount a{125};
    const SheetCount b{70};
    std::cout << "a + b = " << a + b << '\n'
              << "a - b = " << a - b << '\n'
              << "a * 3 = " << a * 3 << '\n'
              << "3 * a = " << 3 * a << '\n'
              << "-a = " << -a << "\n\n";

    std::vector<Article> entries{
        {"10.1000/c", "Vectors", "Petrenko", 2024, a},
        {"10.1000/b", "Memory", "Koval", 2023, b},
        {"10.1000/d", "Sorting", "Petrenko", 2025, SheetCount{210}},
        {"10.1000/a", "Algorithms", "Bondar", 2022, SheetCount{180}},
        {"10.1000/b", "Memory", "Koval", 2023, b}
    };
    std::sort(entries.begin(), entries.end());
    const std::set<Article> unique{entries.begin(), entries.end()};
    ArticleArchive archive;
    for (const auto& article : unique)
    {
        archive.add(article);
        std::cout << article << '\n';
    }
    std::cout << "Vector: " << entries.size() << ", set: " << unique.size()
              << '\n';
    const auto total = std::accumulate(
        unique.begin(), unique.end(), SheetCount{},
        [](SheetCount sum, const Article& article)
        {
            return sum + article.getVolume();
        });
    std::cout << "Total author sheets: " << total << '\n';

    Article parsed;
    std::istringstream valid{"\"10.1000/e\" \"Streams\" \"Koval\" 2026 0.85"};
    if (!(valid >> parsed))
    {
        return 1;
    }
    const Article before = parsed;
    std::istringstream bad{"\"10.1000/e\" \"Streams\" \"Koval\" year 0.85"};
    if (!(bad >> parsed) && parsed.sameContent(before))
    {
        std::cout << "Invalid record rejected; article preserved\n";
    }
    else
    {
        return 1;
    }

    std::ofstream out{"catalog.txt"};
    if (!archive.save(out))
    {
        std::cerr << "Cannot write catalog.txt\n";
        return 1;
    }
    out.close();
    if (!out)
    {
        std::cerr << "Cannot close catalog.txt after writing\n";
        return 1;
    }
    std::cout << "Saved catalog.txt\n";
    std::ifstream in{"catalog.txt"};
    ArticleArchive restored;
    if (!restored.load(in))
    {
        std::cerr << "Cannot read catalog.txt\n";
        return 1;
    }
    std::cout << "Read catalog.txt\n";
    const auto& original = archive.getArticles();
    const auto& loaded = restored.getArticles();
    const bool equal = std::equal(original.begin(), original.end(),
                                  loaded.begin(), loaded.end(),
        [](const Article& first, const Article& second)
        {
            return first.sameContent(second);
        });
    std::cout << "All fields equal: " << std::boolalpha << equal << '\n';
    return equal ? 0 : 1;
}
