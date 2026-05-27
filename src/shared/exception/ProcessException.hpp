#pragma once

#include "AException.hpp"

namespace shared::exception {
class ProcessException : public AException {
  public:
    using AException::AException;
};
}  // namespace shared::exception
