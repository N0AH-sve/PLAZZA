#pragma once

#include "AException.hpp"

namespace shared::exception {
class MutexException : public AException {
  public:
    using AException::AException;
};
}  // namespace shared::exception
