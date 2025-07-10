#include "error.hpp"

#include "SDL3/SDL_error.h"

#include <stdexcept>

SDLException::SDLException(): std::runtime_error(SDL_GetError()) {
}
