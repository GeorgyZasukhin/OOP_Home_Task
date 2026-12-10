#include "access_request.h"
#include "conference_paper.h"
#include "journal_article.h"
#include "preprint.h"
#include "publication_archive.h"

#include <array>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string_view>
#include <utility>

namespace
{
    void check(bool condition, const char* message)
    {
        if (!condition)
        {
            throw std::runtime_error(message);
        }
    }

    auto journal(int year = 2025)
    {
        return std::make_unique<JournalArticle>(
            "10.1000/j", "Journal article", "Bondar", year, SheetCount{125}, 4);
    }

    auto conference(int year = 2025)
    {
        return std::make_unique<ConferencePaper>(
            "10.1000/c", "Conference paper", "Koval", year,
            SheetCount{70}, "Ivano-Frankivsk");
    }

    auto preprint(int year = 2026)
    {
        return std::make_unique<Preprint>(
            "10.1000/p", "Preprint", "Petrenko", year, SheetCount{160},
            "KSU Repository", 2);
    }

    void substitution()
    {
        std::ostringstream out;
        printCard(*journal(), out);
        printCard(*conference(), out);
        printCard(*preprint(), out);
        check(out.str() ==
              "10.1000/j | Journal article | Bondar | 2025 | 1.25 author sheets\n"
              "10.1000/c | Conference paper | Koval | 2025 | 0.70 author sheets\n"
              "10.1000/p | Preprint | Petrenko | 2026 | 1.60 author sheets\n",
              "The same card function must accept all publication types");
    }

    void commonFields()
    {
        const auto article = journal();
        const Publication& base = *article;
        check(base.getDoi() == "10.1000/j"
              && base.getTitle() == "Journal article"
              && base.getAuthor() == "Bondar"
              && base.getYear() == 2025
              && base.getVolume() == SheetCount{125},
              "Publication must keep the fields passed by JournalArticle");
        check(article->getIssueNumber() == 4, "Unexpected journal issue");

        const auto paper = conference();
        check(paper->getVenue() == "Ivano-Frankivsk"
              && paper->takesPlaceIn("Ivano-Frankivsk")
              && !paper->takesPlaceIn("Kyiv"), "Unexpected conference venue");

        const auto draft = preprint();
        check(draft->getRepository() == "KSU Repository"
              && draft->getVersionLabel() == "KSU Repository v2",
              "Unexpected preprint version");
    }

    void mixedArchive()
    {
        PublicationArchive archive;
        archive.add(journal());
        archive.add(conference());
        archive.add(preprint());
        check(archive.size() == 3, "The archive must retain all three entries");
        check(dynamic_cast<const JournalArticle*>(&archive.at(0))
              && dynamic_cast<const ConferencePaper*>(&archive.at(1))
              && dynamic_cast<const Preprint*>(&archive.at(2)),
              "The archive must preserve type and insertion order");
    }

    class TrackedPublication final : public Publication
    {
    public:
        explicit TrackedPublication(int& destroyed)
            : Publication("10.1000/test", "Test", "Tester", 2025, SheetCount{}),
              destroyed_(destroyed)
        {
        }

        ~TrackedPublication() override
        {
            ++destroyed_;
        }

    private:
        int& destroyed_;
    };

    void destruction()
    {
        int destroyed = 0;
        {
            PublicationArchive archive;
            archive.add(std::make_unique<TrackedPublication>(destroyed));
            archive.add(std::make_unique<TrackedPublication>(destroyed));
            check(destroyed == 0, "The archive must own both live publications");
        }
        check(destroyed == 2, "Each derived destructor must run exactly once");
    }

    void overloads()
    {
        const auto article = journal();
        check(article->describe() == "Journal article (2025), journal issue 4",
              "JournalArticle::describe() must include the issue");
        check(article->describe(12) == "10.1000/j    | Journal article (2025)",
              "The using declaration must expose Publication::describe(int)");
    }

    void yearFilter()
    {
        PublicationArchive archive;
        archive.add(journal(2024));
        archive.add(journal());
        archive.add(conference());
        archive.add(preprint());
        const auto results = archive.findByYear(2025);
        check(results.size() == 2, "Expected two publications from 2025");
        check(&results[0].get() == &archive.at(1)
              && &results[1].get() == &archive.at(2),
              "The same year filter must find both types in insertion order");
        check(archive.findByYear(2023).empty(),
              "An absent year must return an empty result");
    }

    void composition()
    {
        auto article = journal();
        AccessPeriod period{"2026-12-10", "2026-12-17"};
        const AccessRequest request{"R-17", *article, period};

        period.expiresOn = "2027-01-01";
        article.reset();
        check(request.getReaderId() == "R-17"
              && request.getPublicationDoi() == "10.1000/j"
              && request.getPeriod().grantedOn == "2026-12-10"
              && request.getPeriod().expiresOn == "2026-12-17",
              "The request must own its period and its copy of the DOI");
    }

    template <typename Action>
    void checkInvalid(Action action, const char* message)
    {
        try
        {
            action();
        }
        catch (const std::invalid_argument&)
        {
            return;
        }
        throw std::runtime_error(message);
    }

    void validation()
    {
        PublicationArchive archive;
        checkInvalid([&archive] { archive.add(nullptr); }, "Accepted null");
        check(archive.size() == 0, "Adding null must leave the archive empty");
        checkInvalid([] { journal(0); }, "Accepted an invalid year");
        checkInvalid([] {
            JournalArticle article{
                "10.1000/j", "Title", "Author", 2025, SheetCount{}, 0};
        }, "Accepted an invalid issue");
        checkInvalid([] {
            ConferencePaper paper{
                "10.1000/c", "Title", "Author", 2025, SheetCount{}, " "};
        }, "Accepted a blank conference venue");
    }
}

int main(int argc, char* argv[])
{
    using Test = std::pair<std::string_view, void (*)()>;
    const std::array<Test, 8> tests{{
        {"substitution", substitution}, {"common_fields", commonFields},
        {"mixed_archive", mixedArchive}, {"destruction", destruction},
        {"overloads", overloads}, {"year_filter", yearFilter},
        {"composition", composition}, {"validation", validation}
    }};

    if (argc > 2)
    {
        std::cerr << "Usage: test_hierarchy [test name]\n";
        return 1;
    }

    const bool runAll = argc == 1;
    std::size_t passed = 0;
    for (const auto& [name, run] : tests)
    {
        if (!runAll && name != argv[1])
        {
            continue;
        }
        try
        {
            run();
            ++passed;
        }
        catch (const std::exception& error)
        {
            std::cerr << name << ": " << error.what() << '\n';
            return 1;
        }
    }

    if (passed == 0)
    {
        std::cerr << "Unknown test: " << argv[1] << '\n';
        return 1;
    }
    if (runAll)
    {
        std::cout << "Passed " << passed << " tests\n";
    }
    return 0;
}
