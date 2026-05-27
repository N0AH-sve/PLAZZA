#pragma once

#include "AException.hpp"

namespace shared::exception {

class WrongCommand : public AException {
  public:
    using AException::AException;
};

}  // namespace shared::exception
