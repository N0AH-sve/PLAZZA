#pragma once

#include "PlazzaException.hpp"

class ProcessException : public PlazzaException {
  public:
    using PlazzaException::PlazzaException;
};
