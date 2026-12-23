//
// Created by Antonin Fruchet on 21/12/2026.
//

#ifndef FUZZY_SETS_SEM_PROJET_XMLPARSINGEXCEPTION_H
#define FUZZY_SETS_SEM_PROJET_XMLPARSINGEXCEPTION_H
#include <stdexcept>


class XMLParsingException : public std::runtime_error
{
public:
  explicit XMLParsingException(const std::string&);
};


#endif //FUZZY_SETS_SEM_PROJET_XMLPARSINGEXCEPTION_H
