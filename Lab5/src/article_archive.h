#pragma once

#include "article.h"

#include <iosfwd>
#include <vector>

class ArticleArchive
{
public:
    void add(Article article);
    const std::vector<Article>& getArticles() const noexcept;

    bool save(std::ostream& out) const;
    bool load(std::istream& in);

private:
    std::vector<Article> articles_;
};
