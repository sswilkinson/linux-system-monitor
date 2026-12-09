
#pragma once

#include <cstdlib>
#include <iostream>

#define CHECK(expression)                                      \
    do                                                         \
    {                                                          \
        if (!(expression))                                     \
        {                                                      \
            std::cerr << "FAILED: " << #expression             \
                      << " at " << __FILE__                    \
                      << ":" << __LINE__ << '\n';              \
            std::exit(EXIT_FAILURE);                           \
        }                                                      \
    } while (false)
