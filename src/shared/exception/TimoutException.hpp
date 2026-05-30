#pragma once

#include "AException.hpp"

namespace shared::exception {

class TimeoutException : public AException {
  public:
    using AException::AException;
};

}  // namespace shared::exception
