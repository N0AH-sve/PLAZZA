#pragma once

#include "AException.hpp"

namespace shared::exception {
class ConditionVariableException : public AException {
  public:
    using AException::AException;
};
}  // namespace shared::exception

