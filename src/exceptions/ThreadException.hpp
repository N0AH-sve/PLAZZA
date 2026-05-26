#pragma once

#include "PlazzaException.hpp"

class ThreadException : public PlazzaException {
  public:
    using PlazzaException::PlazzaException;
};
