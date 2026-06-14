#ifndef DIFFIE_HELLMAN_MODULE_HPP
#define DIFFIE_HELLMAN_MODULE_HPP

#include "common.hpp"
#include <string>

void diffieHellmanFile(const std::string& inputFile,
                        const std::string& outputFile,
                        ull p, ull g, ull privateKey,
                        bool encrypt);

#endif