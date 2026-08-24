#ifndef _ARTICLE_H
#define _ARTICLE_H

#include <ostream>
#include <string>

class Article
{
private:
    std::string title;
    std::string magazineName;
    std::string publicationDate;

public:
    Article(const std::string &title, const std::string &magazineName, const std::string &publicationDate);

    friend std::ostream &operator<<(std::ostream &os, const Article &article);
    void toOs(std::ostream &os) const;

    const std::string getTitle() const;
    bool setTitle(const std::string &title);

    const std::string getMagazineName() const;
    bool setMagazineName(const std::string &magazineName);

    const std::string getPublicationDate() const;
    bool setPublicationDate(const std::string &publicationDate);
};

#endif
