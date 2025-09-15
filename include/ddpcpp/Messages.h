#pragma once
//
// Created by dwkimm01 on 9/14/25.
//
#include <vector>

#include <boost/endian/conversion.hpp>

namespace ddpcpp {
// ---------------------------------------------------------------------------
// Distributed Display Protocol (DDP): http://www.3waylabs.com/ddp/

// ---------------------------------------------------------------------------
// byte 0
constexpr uint8_t DDP_VERSION_01     = 0b1 << 6;

enum class Flags1 : uint8_t {
    None = 0,
    Version  = 0b1 << 6,
    // Reserved bit 0b1 << 5
    TimeCode = 0b1 << 4,
    Storage  = 0b1 << 3,
    Reply    = 0b1 << 2,
    Query    = 0b1 << 1,
    Push     = 0b1 << 0
};

// ---------------------------------------------------------------------------
// byte 1
// Upper 4 bits are reserved
// Lower 4 bits are sequence number: 1-15, the spec says that 0 just means unused but
// using 0 seemed to cause the baldrick8 board to crash.
class nibble_t {
public:
    // Default constructs to 1 since that seems to make it valid on baldrick8
    constexpr nibble_t() : m_value(1) {}

    // Constructs from an integer type, performing range validation.
    constexpr explicit nibble_t(unsigned int value) {
        if (value > 15) {
            throw std::out_of_range("Value exceeds 4-bit range (0-15).");
        }
        m_value = static_cast<std::uint8_t>(value);
    }

    // Use static cast to cast to field type
    constexpr explicit operator uint8_t() const {
        return m_value;
    }

    nibble_t & operator++() {
        ++m_value;
        if (m_value < 1) {
            m_value = 1;
        }
        return *this;
    }

    nibble_t operator++(int) {
        auto cp = *this;
        ++m_value;
        if (m_value < 1) {
            m_value = 1;
        }
        return cp;
    }

private:
    // Bit field to enforce the size
    uint8_t m_value : 4;
};

// ---------------------------------------------------------------------------
// byte 2
enum class DataType : uint8_t {
    Unused = 0, // <-- just use this one with Baldrick board
    CustomerDefined = 0b1 << 7,
    // Reserved 0b1 << 6
    // Undefined = 000 << 3
    RGB = 0b1 << 3,
    HSL = 0b10 << 3,
    RBGW = 0b11 << 3,
    GRAY = 0b100 << 3,
    // BitDepthUndefined = 0
    BitDepth1  = 0b1 << 0,
    BitDepth4  = 0b10 << 0,
    BitDepth8  = 0b11 << 0,
    BitDepth16 = 0b100 << 0,
    BitDepth24 = 0b101 << 0,
    BitDepth32 = 0b110 << 0,
};

// ---------------------------------------------------------------------------
// byte 3
enum class SourceOrDestinationId : uint8_t {
    // Reserved = 0
    DefaultOutputDevice = 1,
    CustomIds249 = 2,
    JsonControlRW = 246,
    JsonConfigRW = 250,
    JSONStatus = 251,
    DmxTransit = 254,
    AllDevices = 255,
};

// ---------------------------------------------------------------------------
// Overload the bitwise operators for enum classes to make setting and unsetting more natural
template <typename Enum>
constexpr std::enable_if_t<std::is_enum_v<Enum>, Enum>
operator|(Enum lhs, Enum rhs) {
    using UnderlyingType = std::underlying_type_t<Enum>;
    return static_cast<Enum>(static_cast<UnderlyingType>(lhs) | static_cast<UnderlyingType>(rhs));
}

template <typename Enum>
constexpr std::enable_if_t<std::is_enum_v<Enum>, Enum>
operator&(Enum lhs, Enum rhs) {
    using UnderlyingType = std::underlying_type_t<Enum>;
    return static_cast<Enum>(static_cast<UnderlyingType>(lhs) & static_cast<UnderlyingType>(rhs));
}

template <typename Enum>
constexpr std::enable_if_t<std::is_enum_v<Enum>, Enum>
operator^(Enum lhs, Enum rhs) {
    using UnderlyingType = std::underlying_type_t<Enum>;
    return static_cast<Enum>(static_cast<UnderlyingType>(lhs) ^ static_cast<UnderlyingType>(rhs));
}

template <typename Enum>
constexpr std::enable_if_t<std::is_enum_v<Enum>, Enum>
operator~(Enum rhs) {
    using UnderlyingType = std::underlying_type_t<Enum>;
    return static_cast<Enum>(~static_cast<UnderlyingType>(rhs));
}

template <typename Enum>
constexpr std::enable_if_t<std::is_enum_v<Enum>, Enum> &
operator|=(Enum & lhs, Enum rhs) {
    lhs = lhs | rhs;
    return lhs;
}

// ---------------------------------------------------------------------------
// Implement a utility function to check for a flag
template <typename Enum>
constexpr std::enable_if_t<std::is_enum_v<Enum>, bool>
has_flag(const Enum flags, const Enum flag_to_check) {
    return (flags & flag_to_check) == flag_to_check;
}


#pragma pack(push, 1) // Push current alignment and set to 1-byte packing
struct DdpHeader {
    uint8_t flags1;   // Version, push, query, reply, storage, timecode
    uint8_t flags2;   // Sequence number (lower 4 bits)
    uint8_t type;     // Data type (e.g., RGB)
    uint8_t id;       // Destination ID (e.g., 1 for default output)
    uint32_t offset;  // Data offset in bytes (Big-Endian, MSB first)
    uint16_t len;     // Data length in bytes (Big-Endian, MSB first)
};
#pragma pack(pop)

// Currently unused
struct DdpTimeCode {
    uint32_t t;
};

constexpr uint16_t DDP_PORT = 4048;
constexpr int32_t DDP_HEADER_LEN = sizeof(DdpHeader);
constexpr int32_t DDP_MAX_DATALEN = 480*3;

struct DistributedDisplayProtocol {
    // Function to construct a DDP header
    static void build_ddp_header
        ( DdpHeader & header
        , const uint32_t offset
        , const uint16_t length
        , const uint8_t sequence
        , const bool push
        , const SourceOrDestinationId src_dest_id = SourceOrDestinationId::DefaultOutputDevice
        ) {

        auto flags1 = Flags1::Version;

        if (push) {
            flags1 |= Flags1::Push;
        }
        header.flags1 = static_cast<uint8_t>(flags1);
        header.flags2 = (sequence & 0x0F);
        header.type = static_cast<uint8_t>(DataType::Unused);
        header.id = static_cast<uint8_t>(src_dest_id);
        header.offset = boost::endian::native_to_big(offset);
        header.len = boost::endian::native_to_big(length);
    }

    static std::vector<uint8_t> build_ddp_payload(const uint16_t length) {
        // Assume RGB for now
        std::vector<uint8_t> payload(3*length, 0);
        return payload;
    }

    static std::vector<uint8_t> build_ddp_payload_off(const uint16_t length) {
        // Assume RGB for now
        std::vector<uint8_t> payload(3*length, 0);
        return payload;
    }

    static std::vector<uint8_t> build_ddp_packet(const int sequence, const std::vector<uint8_t> & pixel_data) {
        // Create the DDP packet
        DdpHeader header;
        // In this example, we send one full packet. The `push` flag is set to true.
        build_ddp_header(header, 0, pixel_data.size(), sequence /*1*/, true);

        // Copy header and pixel data into the packet buffer
        std::vector<uint8_t> packet_buffer;
        const auto header_bytes = reinterpret_cast<uint8_t*>(&header);
        packet_buffer.insert(packet_buffer.end(), header_bytes, header_bytes + sizeof(DdpHeader));
        packet_buffer.insert(packet_buffer.end(), pixel_data.begin(), pixel_data.end());
        return packet_buffer;
    }

    static bool set_rgb(std::vector<uint8_t> & pixel_data, const int index, const uint8_t red, const uint8_t green, const uint8_t blue) {
        const auto offset_red = (3 * index);
        const auto offset_green = offset_red + 1;
        const auto offset_blue = offset_green + 1;

        if (offset_blue >= pixel_data.size()) {
            return false;
        }

        pixel_data[offset_red] = red;
        pixel_data[offset_green] = green;
        pixel_data[offset_blue] = blue;
        return true;
    }
};
}