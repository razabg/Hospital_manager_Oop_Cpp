#include "Research/Article.h"

Article::Article(const std::string &title, const std::string &magazineName, const std::string &publicationDate)
{
    setTitle(title);
    setMagazineName(magazineName);
    setPublicationDate(publicationDate);
}

void Article::toOs(std::ostream &os) const
{
    os << title << " (" << magazineName << ", " << publicationDate << ")";
}

std::ostream &operator<<(std::ostream &os, const Article &article)
{
    article.toOs(os);
    return os;
}

const std::string Article::getTitle() const
{
    return title;
}

bool Article::setTitle(const std::string &title)
{
    if (title.length() > 0 && title.length() < 50)
    {
        this->title = title;
        return true;
    }

    return false;
}

const std::string Article::getMagazineName() const
{
    return magazineName;
}

bool Article::setMagazineName(const std::string &magazineName)
{
    if (magazineName.length() > 0 && magazineName.length() < 25)
    {
        this->magazineName = magazineName;
        return true;
    }

    return false;
}

const std::string Article::getPublicationDate() const
{
    return publicationDate;
}

bool Article::setPublicationDate(const std::string &publicationDate)
{
    if (publicationDate.length() > 0 && publicationDate.length() < 25)
    {
        this->publicationDate = publicationDate;
        return true;
    }

    return false;
}
