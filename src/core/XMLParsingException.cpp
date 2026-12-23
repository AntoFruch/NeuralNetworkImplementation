//
// Created by Antonin Fruchet on 21/12/2026.
//

#include "XMLParsingException.h"

XMLParsingException::XMLParsingException(const std::string& message) : runtime_error(message)
{
}
