#pragma once

#include "AException.hpp"

namespace shared::exception {
class ThreadException : public AException {
  public:
    using AException::AException;
};
}  // namespace shared::exception
