#ifndef SERIALIZATION_HPP
#define SERIALIZATION_HPP

#include "BatchNode.hpp"
#include <string>
#include <fstream>

class Serialization {
public:
    static bool serializeToCsv(BatchNode* head, const std::string& filename);
};

#endif // SERIALIZATION_HPP