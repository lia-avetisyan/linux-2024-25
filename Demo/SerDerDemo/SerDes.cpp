#include <iostream>
#include <fstream>
#include "SerDerUtils/SerDes.h"

struct Data {

    int id;
    double value;

};


int main() {
    Data data1 = {42, 3.14};
    Data data2;

    try {
        serialize(data1, "data.bin");
        deserialize(data2, "data.bin");

        std::cout << "Deserialized data: id = " << data2.id << ", value = " << data2.value << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}
