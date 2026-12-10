#include "Algorithms.h"
#include "access_request.h"
#include "conference_paper.h"
#include "journal_article.h"
#include "preprint.h"
#include "publication_archive.h"

#include <algorithm>
#include <iostream>
#include <memory>
#include <numeric>
#include <string>
#include <vector>

int main()
{
    Catalog<int> issues;
    issues.add(5);
    issues.add(1);
    issues.add(4);
    std::sort(issues.begin(), issues.end());

    std::cout << "Journal issues: ";
    catalog::printAll(issues, std::cout);
    const auto largeIssue = [](int number) { return number >= 4; };
    if (const auto found = catalog::findIf(issues, largeIssue);
        found != issues.end())
    {
        std::cout << "First issue >= 4: " << *found << '\n';
    }
    std::cout << "Issue count >= 4: " << catalog::countIf(issues, largeIssue)
              << "\nIssue sum: " << catalog::reduce(issues, 0, std::plus<>{})
              << '\n';
    const auto issueLabels = catalog::transformTo(issues, [](int number)
    {
        return "Issue #" + std::to_string(number);
    });
    catalog::printAll(issueLabels, std::cout);

    Catalog<std::string> authors;
    authors.add("Bondar");
    authors.add("Koval");
    authors.add("Petrenko");
    std::cout << "\nAuthors\n";
    catalog::printAll(authors, std::cout);
    const auto hasK = [](const std::string& name)
    {
        return !name.empty() && name.front() == 'K';
    };
    if (const auto found = catalog::findIf(authors, hasK); found != authors.end())
    {
        std::cout << "First author starting with K: " << *found << '\n';
    }
    std::cout << "Author count starting with K: " << catalog::countIf(authors, hasK)
              << '\n';
    const auto nameLengths = catalog::transformTo(authors, [](const auto& name)
    {
        return name.size();
    });
    std::cout << "Name lengths: ";
    catalog::printAll(nameLengths, std::cout);
    const auto totalLength = catalog::reduce(authors, std::size_t{},
        [](std::size_t total, const std::string& name)
        {
            return total + name.size();
        });
    std::cout << "Total name length: " << totalLength << '\n';

    Catalog<JournalArticle> articles;
    articles.add(JournalArticle{
        "10.1000/archive.1", "Archive indexes", "Bondar", 2025, 4,
        SheetCount{125}, SheetCount{15}, {"Hnatiuk", "Koval"}});
    articles.add(JournalArticle{
        "10.1000/archive.2", "Metadata quality", "Petrenko", 2026, 5,
        SheetCount{95}, SheetCount{5}, {"Koval"}});

    std::cout << "\nArticles\n";
    catalog::printAll(articles, std::cout);
    const auto from2025 = [](const JournalArticle& item)
    {
        return item.getYear() == 2025;
    };
    if (const auto found = catalog::findIf(articles, from2025);
        found != articles.end())
    {
        std::cout << "First article from 2025: " << found->getTitle() << '\n';
    }
    std::cout << "Article count from 2025: " << catalog::countIf(articles, from2025)
              << '\n';

    const auto titles = catalog::transformTo(articles, [](const JournalArticle& item)
    {
        return item.getTitle();
    });
    std::cout << "Titles\n";
    catalog::printAll(titles, std::cout);
    const auto volume = catalog::reduce(articles, SheetCount{},
        [](SheetCount total, const JournalArticle& item)
        {
            return total + item.getVolume();
        });
    std::cout << "Article volume: " << volume << " author sheets\n";

    Catalog<int> growth;
    std::vector<std::size_t> capacities;
    for (int number = 1; number <= 9; ++number)
    {
        growth.add(number);
        capacities.push_back(growth.capacity());
    }
    std::cout << "\nCapacity after each insertion: ";
    catalog::printAll(capacities, std::cout);

    Catalog<bool> indexed;
    indexed.add(true);
    indexed.add(false);
    std::cout << "Indexed: ";
    catalog::printAll(indexed, std::cout);

    PublicationArchive archive;
    archive.add(articles.at(0).cloneOwned());
    archive.add(std::make_unique<ConferencePaper>(
        "10.1000/archive.3", "Searching collections", "Koval", 2025,
        "Ivano-Frankivsk", 28000, 2));
    archive.add(std::make_unique<Preprint>(
        "10.1000/archive.4", "Digital archives", "Hnatiuk", 2026,
        SheetCount{160}, "KSU Repository", 2, 0));
    std::cout << "\nPolymorphic archive\n";
    archive.printCatalog(std::cout);
    const AccessRequest request{
        "R-17", archive.at(0), {"2026-12-10", "2026-12-17"}};
    archive.clear();
    std::cout << "Archive after clear: " << archive.size() << '\n'
              << "Access request DOI: " << request.getPublicationDoi() << '\n';
}
