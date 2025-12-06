#include <zmq.hpp>
#include <iostream>
#include <string>
#include <ctime>     
#include <cstdlib>    
#include <windows.h> 

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "usage: " << argv[0] << " client_id\n";
        return 1;
    }

    std::string clientID = argv[1];

    zmq::context_t ctx(1);

    zmq::socket_t subscriber(ctx, zmq::socket_type::sub);
    subscriber.set(zmq::sockopt::subscribe, "");
    subscriber.connect("tcp://localhost:5557");

    zmq::socket_t publisher(ctx, zmq::socket_type::push);
    publisher.connect("tcp://localhost:5558");

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    while (true) {
        zmq::pollitem_t items[] = {
            { static_cast<void*>(subscriber), 0, ZMQ_POLLIN, 0 }
        };

        zmq::poll(items, 1, std::chrono::milliseconds(100));

        if (items[0].revents & ZMQ_POLLIN) {
            zmq::message_t message;
            subscriber.recv(message, zmq::recv_flags::none);

            std::string msg_str(static_cast<char*>(message.data()), message.size());
            std::cout << clientID << ": receive status => " << msg_str << std::endl;
        }
        else {
            int randVal = std::rand() % 100 + 1;  
            if (randVal < 10) {
                Sleep(1000);

                std::string msg = "(" + clientID + ":ON)";
                publisher.send(zmq::buffer(msg), zmq::send_flags::none);

                std::cout << clientID << ": send status - activated" << std::endl;
            }
            else if (randVal > 90) {
                Sleep(1000);

                std::string msg = "(" + clientID + ":OFF)";
                publisher.send(zmq::buffer(msg), zmq::send_flags::none);

                std::cout << clientID << ": send status - deactivated" << std::endl;
            }
        }
    }

    return 0;
}
