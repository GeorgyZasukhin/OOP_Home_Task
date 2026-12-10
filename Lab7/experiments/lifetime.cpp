#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Publication
{
public:
#ifndef NONVIRTUAL_DESTRUCTOR
    virtual
#endif
    ~Publication() = default;
};

class JournalArticle final : public Publication
{
public:
    explicit JournalArticle(int& destroyed) : destroyed_(destroyed)
    {
        std::cout << "JournalArticle ctor\n";
    }

    ~JournalArticle()
    {
        ++destroyed_;
        std::cout << "JournalArticle dtor\n";
    }

private:
    int& destroyed_;
    std::string abstract_ = std::string(150, 'a');
};

int main()
{
    std::cout << std::unitbuf;
    int destroyed = 0;
    std::vector<std::unique_ptr<Publication>> archive;
    archive.push_back(std::make_unique<JournalArticle>(destroyed));
    archive.push_back(std::make_unique<JournalArticle>(destroyed));
    archive.clear();
    std::cout << "Destroyed: " << destroyed << " of 2\n";
}
