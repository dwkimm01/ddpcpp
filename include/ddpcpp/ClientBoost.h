#pragma once
//
// Created by dwkimm01 on 9/14/25.
//
#include <vector>
#include <boost/asio.hpp>
#include "ddpcpp/Messages.h"

namespace ddpcpp {
class ClientBoost {
public:

    static void send_ddp_packet(boost::asio::ip::udp::socket & socket, const boost::asio::ip::udp::endpoint & endpoint, const std::vector<uint8_t> & pixel_data, nibble_t sequence_number) {
        try {
            const auto packet_buffer = DistributedDisplayProtocol::build_ddp_packet(static_cast<uint8_t>(sequence_number), pixel_data);
            const auto bytes_sent = socket.send_to(boost::asio::buffer(packet_buffer), endpoint);
            if (bytes_sent != packet_buffer.size()) {
                std::cout << "Bytes sent mismatch" << std::endl;
            }
        } catch (std::exception& e) {
            std::cerr << "Exception: " << e.what() << std::endl;
        }
    }
};
}
