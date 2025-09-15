# ddpcpp
Distributed Display Protocol in C++

# Client Implementation for sending DDP packets

Purpose of this is to send the Baldrick8 commands to set RGB colors

## Usage
```shell
ddpcpp_client host [port] [num_pixels]
```

## Dependencies
Uses BOOST for sending packets and the core enums and structs use BOOST for endian conversion but that
could be easily changed.

## Building
```shell
conan install . --output-folder=build -c tools.build:jobs=1 --build=missing
cmake -S . -B ./build
cmake --build ./build
```

# TODO
- [ ] Server implementation for receiving and parsing DDP packets
- [ ] Time spec

# Links
[DDP Spec on 3waylabs](http://www.3waylabs.com/ddp/)
[Let's Parse DDP](https://blog.jonasbengtson.se/ddp-distributed-display-protocol)