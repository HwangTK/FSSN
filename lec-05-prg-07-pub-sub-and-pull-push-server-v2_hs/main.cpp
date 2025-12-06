#include <zmq.hpp>
#include <iostream>

int main() {
    zmq::context_t ctx{ 1 };

    zmq::socket_t publisher(ctx, zmq::socket_type::pub);
    publisher.bind("tcp://*:5557");
        zmq::socket_t collector(ctx, zmq::socket_type::pull);
    collector.bind("tcp://*:5558");

    while (true) {
        zmq::message_t message;

        collector.recv(message, zmq::recv_flags::none);

        std::string msg_str(static_cast<char*>(message.data()), message.size());
        std::cout << "server: publishing update => " << msg_str << std::endl;

        publisher.send(message, zmq::send_flags::none);
    }

    return 0;
}
