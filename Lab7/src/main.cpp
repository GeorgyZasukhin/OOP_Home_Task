#include "access_request.h"
#include "conference_paper.h"
#include "journal_article.h"
#include "preprint.h"
#include "publication_archive.h"

#include <iostream>
#include <memory>

int main()
{
    const JournalArticle article{
        "10.1000/archive.1", "Archive indexes", "Bondar", 2025, 4,
        SheetCount{125}, SheetCount{15}, {"Hnatiuk", "Koval"}};
    const ConferencePaper paper{
        "10.1000/archive.2", "Searching collections", "Koval", 2025,
        "Ivano-Frankivsk", 28000, 2};

    std::cout << "Direct calls\n" << article.describe() << '\n'
              << paper.describe() << "\n\nCalls through Publication&\n";
    printPublication(article, std::cout);
    printPublication(paper, std::cout);

    PublicationArchive archive;
    archive.add(article.cloneOwned());
    archive.add(paper.cloneOwned());
    archive.add(std::make_unique<Preprint>(
        "10.1000/archive.3", "Metadata quality", "Petrenko", 2026,
        SheetCount{160}, "KSU Repository", 2, 0));

    std::cout << "\nArchive (" << archive.size() << ")\n";
    archive.printCatalog(std::cout);
    std::cout << "Total volume: " << archive.totalVolume()
              << " author sheets\n";
    if (const Publication* best = archive.mostCoauthors())
    {
        std::cout << "Most coauthors: " << best->getTitle() << " ("
                  << best->getCoauthorCount() << ")\n";
    }

    std::cout << "\nPublications with coauthors\n";
    for (const auto& description : archive.filterDescriptions(
             [](const Publication& item) { return item.getCoauthorCount() > 0; }))
    {
        std::cout << description << '\n';
    }

    const AccessRequest request{
        "R-17", archive.at(0), {"2026-12-10", "2026-12-17"}};
    archive.clear();
    std::cout << "\nArchive after clear: " << archive.size() << '\n'
              << "Access request: " << request.getReaderId()
              << " -> " << request.getPublicationDoi() << '\n';
}
