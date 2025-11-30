#include <iostream>
#include <zmq.hpp>
#include <windows.h>  

int main() {
    zmq::context_t context(1);
    zmq::socket_t socket(context, zmq::socket_type::rep);
    socket.bind("tcp://*:5555");

    while (true) {
        zmq::message_t req;
        socket.recv(req);
        std::cout << "Received: " << req.to_string() << std::endl;


        Sleep(1000);  

        socket.send(zmq::buffer("World"));
    }
}
