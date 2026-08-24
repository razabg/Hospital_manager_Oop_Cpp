#ifndef _RESEARCHER_H
#define _RESEARCHER_H

#include <ostream>
#include <string>
#include <vector>
#include "Research/Article.h"

class Researcher
{
protected:
    std::string name;
    unsigned workerID;
    std::vector<Article> articles;
    static int idCounter;

public:
    Researcher(const std::string &name);

    friend std::ostream &operator<<(std::ostream &os, const Researcher &researcher);
    virtual void toOs(std::ostream &os) const;

    const std::string getName() const;
    bool setName(const std::string &name);

    unsigned getWorkerID() const;

    Researcher &operator+=(const Article &article);
    unsigned getArticleCount() const;
    const Article &getArticleAt(unsigned index) const;
};

#endif
