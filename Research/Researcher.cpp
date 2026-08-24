#include "Research/Researcher.h"

int Researcher::idCounter = 0;

Researcher::Researcher(const std::string &name) : workerID(++idCounter)
{
    setName(name);
}

void Researcher::toOs(std::ostream &os) const
{
    os << " - " << articles.size() << " articles";
}

std::ostream &operator<<(std::ostream &os, const Researcher &researcher)
{
    os << researcher.name << " (" << researcher.workerID << ")";
    researcher.toOs(os);
    return os;
}

const std::string Researcher::getName() const
{
    return name;
}

bool Researcher::setName(const std::string &name)
{
    if (name.length() > 0 && name.length() < 25)
    {
        this->name = name;
        return true;
    }

    return false;
}

unsigned Researcher::getWorkerID() const
{
    return workerID;
}

Researcher &Researcher::operator+=(const Article &article)
{
    articles.push_back(article);
    return *this;
}

unsigned Researcher::getArticleCount() const
{
    return articles.size();
}

const Article &Researcher::getArticleAt(unsigned index) const
{
    return articles[index];
}
