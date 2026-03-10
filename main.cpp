#include "lib/serializator.h"

const std::string inputPath = "data/inlet.in";
const std::string outputPath = "data/outlet.out";

int main() {
    Serializator serializer;
    serializer.SerializeListNode(inputPath, outputPath);
    return 0;
}