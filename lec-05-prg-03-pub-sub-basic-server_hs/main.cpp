#include <iostream>
#include <zmq.hpp>
#include <cstdlib>
#include <ctime>

int main() {
    std::srand((unsigned)std::time(nullptr));

    zmq::context_t ctx(1);
    zmq::socket_t socket(ctx, zmq::socket_type::pub);
    socket.bind("tcp://*:5556");

    while (true) {
        int zipcode = std::rand() % 99999 + 1;
        int temperature = std::rand() % 215 - 80;
        int relhumidity = std::rand() % 50 + 10;

        socket.send(zmq::buffer(
            std::to_string(zipcode) + " " +
            std::to_string(temperature) + " " +
            std::to_string(relhumidity)
        ));
    }
}
