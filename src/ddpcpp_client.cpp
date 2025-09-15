//
// Created by dwkimm01 on 9/14/25.
//
#include <functional>
#include <iostream>
#include <string>
#include "ddpcpp/ClientBoost.h"
using namespace std;
using namespace ddpcpp;


int main(int argc, char* argv[])
{
   cout << "ddpcpp clent starting" << endl;

   if (argc < 2) {
      cerr << "Need at least a hostname\n";
      return -1;
   }

   const string host = argv[1];
   const unsigned short port = argc > 2 ? stoul(argv[2]) : 4048;
   const int pixel_count = argc > 3 ? stoul(argv[3]) : 25;
   nibble_t seq;

   using namespace boost::asio;
   io_context io_context;

   using namespace boost::asio::ip;
   udp::resolver resolver(io_context);
   udp::endpoint endpoint = *resolver.resolve(udp::v4(), host, std::to_string(port)).begin();
   udp::socket socket(io_context);
   socket.open(udp::v4());


   const std::function<void()> turn_off = [&] {
      cout << "Turning off" << endl;
      const auto pixel_data = DistributedDisplayProtocol::build_ddp_payload_off(pixel_count);
      ++seq;
      ClientBoost::send_ddp_packet(socket, endpoint, pixel_data, seq);
   };

   const std::function<void(int)> turn_on = [&](int initial_offset) {
      cout << "Turning red" << endl;
      auto pixel_data = DistributedDisplayProtocol::build_ddp_payload(pixel_count);
      ++seq;
      for (int i = initial_offset; i < pixel_data.size(); i += 3) {
         pixel_data.at(i) = 128;
      }
      ClientBoost::send_ddp_packet(socket, endpoint, pixel_data, seq);
   };

   turn_on(0);
   this_thread::sleep_for(3s);
   turn_on(1);
   this_thread::sleep_for(3s);
   turn_on(2);
   this_thread::sleep_for(3s);
   turn_off();

   cout << "ddpcpp clent done" << endl;
   return 0;
}