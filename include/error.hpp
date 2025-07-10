#pragma once

#include <stdexcept>

class SDLException: public std::runtime_error {
public:
    SDLException();
};
