#pragma once

#include "PlazzaException.hpp"

class MutexException : public PlazzaException {
  public:
    using PlazzaException::PlazzaException;
};
