#include "article_archive.h"

#include <istream>
#include <ostream>
#include <utility>

void ArticleArchive::add(Article article)
{
    articles_.push_back(std::move(article));
}

const std::vector<Article>& ArticleArchive::getArticles() const noexcept
{
    return articles_;
}

bool ArticleArchive::save(std::ostream& out) const
{
    for (const auto& article : articles_)
    {
        if (!(out << article << '\n'))
        {
            return false;
        }
    }
    return static_cast<bool>(out);
}

bool ArticleArchive::load(std::istream& in)
{
    if (in.fail())
    {
        return false;
    }
    std::vector<Article> loaded;
    while (!in.eof())
    {
        in >> std::ws;
        if (in.fail())
        {
            return false;
        }
        if (in.eof())
        {
            break;
        }
        Article article;
        if (!(in >> article))
        {
            return false;
        }
        loaded.push_back(std::move(article));
    }
    articles_.swap(loaded);
    return true;
}
