#include <iostream>
#include <sstream>
#include <string>
#include <zmq.hpp>

int main(int argc, char* argv[]) {
    // Socket to talk to server
    zmq::context_t context(1);
    zmq::socket_t socket(context, zmq::socket_type::sub);

    std::cout << "Collecting updates from weather server..." << std::endl;
    socket.connect("tcp://localhost:5556");

    // Subscribe to zipcode, default is 10001
    std::string zip_filter = (argc > 1) ? argv[1] : "10001";
    socket.set(zmq::sockopt::subscribe, zip_filter);


    // Process 20 updates
    int total_temp = 0;
    int update_nbr = 0;

    for (update_nbr = 0; update_nbr < 20; update_nbr++) {
        zmq::message_t msg;
        socket.recv(msg);

        std::string s(static_cast<char*>(msg.data()), msg.size());
        std::istringstream iss(s);

        std::string zipcode, temperature, relhumidity;
        iss >> zipcode >> temperature >> relhumidity;

        total_temp += std::stoi(temperature);

        std::cout << "Receive temperature for zipcode '"
            << zip_filter << "' was " << temperature << " F\n";
    }

    std::cout << "Average temperature for zipcode '"
        << zip_filter << "' was "
        << (total_temp / (update_nbr)) << " F\n";

    return 0;
}
