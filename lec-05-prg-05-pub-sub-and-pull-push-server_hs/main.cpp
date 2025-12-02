#include <zmq.hpp>
#include <iostream>
#include <string>

int main() {
    // context and sockets
    zmq::context_t context{ 1 };

    zmq::socket_t publisher{ context, zmq::socket_type::pub };
    zmq::socket_t collector{ context, zmq::socket_type::pull };

    publisher.bind("tcp://*:5557");
    collector.bind("tcp://*:5558");

    while (true) {
        zmq::message_t message;

        // PULL 소켓에서 메시지 수신 (blocking)
        collector.recv(message, zmq::recv_flags::none);

        // 출력용으로 string으로 변환 (옵션)
        std::string data(static_cast<char*>(message.data()), message.size());
        std::cout << "I: publishing update " << data << std::endl;

        // 받은 메시지를 그대로 PUB 소켓으로 전송
        publisher.send(message, zmq::send_flags::none);
    }

    return 0;
}
