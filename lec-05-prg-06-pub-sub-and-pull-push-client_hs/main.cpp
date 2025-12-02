#include <zmq.hpp>
#include <zmq.h>        
#include <iostream>
#include <string>
#include <random>

int main() {
    zmq::context_t context{ 1 };

    zmq::socket_t subscriber{ context, zmq::socket_type::sub };
    subscriber.set(zmq::sockopt::subscribe, "");      
    subscriber.connect("tcp://localhost:5557");

    zmq::socket_t publisher{ context, zmq::socket_type::push };
    publisher.connect("tcp://localhost:5558");

    // random seed
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(1, 100);

    while (true) {
        zmq_pollitem_t items[] = {
            { static_cast<void*>(subscriber), 0, ZMQ_POLLIN, 0 }
        };

        zmq_poll(items, 1, 100);

        if (items[0].revents & ZMQ_POLLIN) {
            zmq::message_t msg;
            subscriber.recv(msg, zmq::recv_flags::none);

            std::string data(static_cast<char*>(msg.data()), msg.size());
            std::cout << "I: received message " << data << std::endl;
        }
        else {
            int rand_val = dist(rng);
            if (rand_val < 10) {
                std::string payload = std::to_string(rand_val);
                zmq::message_t msg(payload.data(), payload.size());

                publisher.send(msg, zmq::send_flags::none);
                std::cout << "I: sending message " << rand_val << std::endl;
            }
        }
    }

    return 0;
}
