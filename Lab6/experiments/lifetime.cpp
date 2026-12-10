#include <iostream>
#include <memory>
#include <string>

class Publication
{
public:
    Publication() : title_("Archive indexes")
    {
        std::cout << "Publication ctor\n";
    }

#ifndef NONVIRTUAL_DESTRUCTOR
    virtual
#endif
    ~Publication()
    {
        std::cout << "Publication dtor\n";
    }

    const std::string& getTitle() const noexcept
    {
        return title_;
    }

private:
    std::string title_;
};

class JournalArticle final : public Publication
{
public:
    JournalArticle()
    {
        std::cout << "JournalArticle ctor\n";
    }

    ~JournalArticle()
    {
        std::cout << "JournalArticle dtor\n";
    }

    int getIssueNumber() const noexcept
    {
        return issueNumber_;
    }

private:
    int issueNumber_ = 4;
    std::string abstract_ = std::string(150, 'a');
};

void byValue(Publication publication)
{
    std::cout << "byValue title: " << publication.getTitle() << '\n';
}

int main(int argc, char**)
{
    std::cout << std::unitbuf;
    if (argc > 1)
    {
        const JournalArticle article;
        std::cout << "Journal issue: " << article.getIssueNumber() << '\n';
        byValue(article);
        return 0;
    }
    std::unique_ptr<Publication> article = std::make_unique<JournalArticle>();
}
